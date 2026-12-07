// Loso Relay agent - JUCE console app (juce_core + juce_cryptography).
// DRAFT for three-agent review (ChatGPT + Muse) - DO NOT DEPLOY until reviewed and approved by Loso Jones.
//
//   LosoRelay --config <file> --plan <job-id>      show what a job would run (no execution)
//   LosoRelay --config <file> --approve <job-id>   Loso types YES locally; records sha256 approval
//   LosoRelay --config <file> --run-once           pull main, run approved jobs, publish results
//   LosoRelay --config <file> --watch              same, every pollSeconds, until Ctrl+C or STOP file
//   add --no-push to keep results local (dry run of the publish step)
#include "RelayCore.h"
#include <iostream>
#include <csignal>

using namespace juce;
using namespace loso;

static const char* agentVersion = "0.1.0-draft";
static std::atomic<bool> stopRequested { false };

//==============================================================================
/** Drains a child's output on its own thread so a silent/hung child can still be timed out,
    and keeps reading past the cap (discarding) so a chatty child can't deadlock on a full pipe. */
class OutputDrain : public Thread
{
public:
    OutputDrain (ChildProcess& p, int capBytes) : Thread ("relay-drain"), proc (p), cap (capBytes) {}
    void run() override
    {
        char buf[8192];
        while (! threadShouldExit())
        {
            auto n = proc.readProcessOutput (buf, sizeof (buf));
            if (n <= 0) break;
            const ScopedLock sl (lock);
            auto room = jmax (0, cap - (int) data.getSize());
            data.append (buf, (size_t) jmin (room, n));
            dropped += n - jmin (room, n);
        }
    }
    String text() const { const ScopedLock sl (lock); return data.toString(); }
    int64 droppedBytes() const { const ScopedLock sl (lock); return dropped; }
private:
    ChildProcess& proc;
    int cap;
    CriticalSection lock;
    MemoryBlock data;
    int64 dropped = 0;
};

struct RunResult { int exitCode = -1; bool timedOut = false; bool started = false; String output; int64 dropped = 0; };

/** No shell, ever: juce::ChildProcess with an argument StringArray. juce::ChildProcess has no
    working-directory parameter, so the agent sets its own CWD to the (validated) sandbox folder
    just before spawning (execution is single-threaded) and restores it afterwards. */
static RunResult runProcess (const StringArray& argv, const File& cwd, int timeoutMs, int capBytes)
{
    RunResult r;
    auto previous = File::getCurrentWorkingDirectory();
    cwd.setAsCurrentWorkingDirectory();

    ChildProcess proc;
    r.started = proc.start (argv, ChildProcess::wantStdOut | ChildProcess::wantStdErr);
    previous.setAsCurrentWorkingDirectory();
    if (! r.started) return r;

    OutputDrain drain (proc, capBytes);
    drain.startThread();
    if (! proc.waitForProcessToFinish (timeoutMs))
    {
        r.timedOut = true;
        proc.kill(); // NOTE: kills the direct child only; grandchildren (rustc, node) may survive - see README.
    }
    drain.stopThread (5000);
    r.exitCode = r.timedOut ? -1 : (int) proc.getExitCode();
    r.output = drain.text();
    r.dropped = drain.droppedBytes();
    return r;
}

//==============================================================================
// Internal git calls on the relay CLONE (fixed commands, never from a job).
static StringArray gitBase (const RelayConfig& cfg)
{
    return { cfg.programs["git"], "--no-pager", "-c", "core.hooksPath=__loso_relay_no_hooks__",
             "-c", "core.fsmonitor=false", "-C", cfg.clone.getFullPathName() };
}

static RunResult git (const RelayConfig& cfg, StringArray args, int timeoutMs = 120000)
{
    auto argv = gitBase (cfg);
    argv.addArray (args);
    return runProcess (argv, cfg.clone, timeoutMs, 1 << 20);
}

static bool pullMain (const RelayConfig& cfg, String& error)
{
    auto head = git (cfg, { "rev-parse", "--abbrev-ref", "HEAD" });
    if (head.output.trim() != cfg.branch) { error = "relay clone is not on " + cfg.branch + " (it is on '" + head.output.trim() + "')"; return false; }
    auto r = git (cfg, { "pull", "--ff-only", "--quiet", "origin", cfg.branch });
    if (r.exitCode != 0) { error = "git pull failed: " + redact (r.output); return false; }
    return true;
}

//==============================================================================
static File approvalsFile (const RelayConfig& cfg) { return cfg.stateDir.getChildFile ("approvals.local.tsv"); }
static File doneMarker (const RelayConfig& cfg, const String& id) { return cfg.stateDir.getChildFile ("done").getChildFile (id + ".done"); }
static File jobFileFor (const RelayConfig& cfg, const String& id) { return cfg.clone.getChildFile ("relay/jobs/pending/" + id + ".json"); }

static String findApproval (const RelayConfig& cfg, const String& id, const String& sha)
{
    StringArray lines;
    approvalsFile (cfg).readLines (lines);
    for (auto& l : lines)
    {
        auto f = StringArray::fromTokens (l, "\t", "");
        if (f.size() >= 4 && f[0] == id && f[1] == sha) return l;
    }
    return {};
}

static void printPlan (const PlannedJob& job, const RelayConfig& cfg)
{
    std::cout << "\n=== Relay batch " << job.id << " ===\n"
              << "sha256:       " << job.sha256 << "\n"
              << "submitted by: " << job.submittedBy << "\n"
              << "description:  " << job.description << "\n"
              << "network:      " << (job.network ? "ALLOWED (deps may be downloaded!)" : "off (--offline forced where supported)") << "\n"
              << "timeout/step: " << job.timeoutSeconds << " s, output cap " << cfg.outputCapBytes << " bytes\n"
              << "sandbox:      " << cfg.sandbox.getFullPathName() << "\n\n";
    int i = 0;
    for (auto& s : job.steps)
        std::cout << "  " << ++i << ". " << s.display << "\n";
    std::cout << "\nWARNING: cargo build scripts, npm scripts, CMake and test code can run ANY code as your\n"
                 "Windows user. Approve only if you trust what these steps build or run.\n";
}

static bool loadAll (const RelayConfig& cfg, Allowlist& allow, String& error)
{
    if (! allow.loadFromFile (cfg.allowlistFile, error)) return false;
    auto repoCopy = cfg.clone.getChildFile ("relay/agent/allowlist.json");
    if (repoCopy.existsAsFile() && sha256OfFile (repoCopy) != sha256OfFile (cfg.allowlistFile))
        std::cout << "NOTE: the repo's allowlist.json differs from your pinned local copy. The LOCAL copy is used.\n"
                     "      Review the repo change before copying it over.\n";
    return true;
}

static int cmdPlan (const RelayConfig& cfg, const String& idOrPath)
{
    Allowlist allow; String error;
    if (! loadAll (cfg, allow, error)) { std::cerr << error << "\n"; return 2; }
    File f = File::isAbsolutePath (idOrPath) ? File (idOrPath) : jobFileFor (cfg, idOrPath);
    PlannedJob job;
    if (! planJob (f, allow, cfg, job, error)) { std::cerr << "REJECTED: " << error << "\n"; return 3; }
    printPlan (job, cfg);
    std::cout << "\nPlan only - nothing was run.\n";
    return 0;
}

static int cmdApprove (const RelayConfig& cfg, const String& id)
{
    Allowlist allow; String error;
    if (! isValidJobId (id)) { std::cerr << "bad job id\n"; return 2; }
    if (! pullMain (cfg, error)) { std::cerr << error << "\n"; return 2; }
    if (! loadAll (cfg, allow, error)) { std::cerr << error << "\n"; return 2; }

    PlannedJob job;
    if (! planJob (jobFileFor (cfg, id), allow, cfg, job, error)) { std::cerr << "REJECTED: " << error << "\n"; return 3; }
    printPlan (job, cfg);

    std::cout << "\nType YES (capitals) to approve batch " << id << ", anything else cancels: " << std::flush;
    std::string answer;
    std::getline (std::cin, answer);
    if (String (answer).trim() != "YES") { std::cout << "Not approved. Nothing recorded.\n"; return 1; }

    auto line = id + "\t" + job.sha256 + "\t" + Time::getCurrentTime().toISO8601 (true) + "\t" + cfg.approver
              + "\t" + SystemStats::getComputerName();
    approvalsFile (cfg).appendText (line + "\n", false, false, "\n");
    std::cout << "Approved and recorded locally:\n  " << line << "\n"
              << "It runs on the next poll (or run --run-once). The approval line is published with the results.\n";
    return 0;
}

//==============================================================================
static String sandboxGitDiff (const RelayConfig& cfg)
{
    if (! cfg.sandbox.getChildFile (".git").exists()) return "(sandbox is not a git repo - no diff; see summary.json changedFiles)\n";
    StringArray argv { cfg.programs["git"], "--no-pager", "-c", "core.hooksPath=__loso_relay_no_hooks__",
                       "-c", "core.fsmonitor=false", "-c", "protocol.allow=never" };
    auto excl = StringArray { "--", ".", ":(exclude,glob)**/.env*", ":(exclude,glob)**/*.key", ":(exclude,glob)**/*.pem",
                              ":(exclude,glob)**/.npmrc", ":(exclude,glob)**/credentials*",
                              ":(exclude,glob)**/target/**", ":(exclude,glob)**/node_modules/**", ":(exclude,glob)**/build/**" };
    auto a = argv; a.addArray ({ "status", "--short", "--untracked-files=all" }); a.addArray (excl);
    auto b = argv; b.addArray ({ "diff", "--no-ext-diff", "--no-textconv", "HEAD" }); b.addArray (excl);
    auto st = runProcess (a, cfg.sandbox, 60000, cfg.outputCapBytes);
    auto df = runProcess (b, cfg.sandbox, 60000, cfg.outputCapBytes);
    return "# git status --short\n" + st.output + "\n# git diff HEAD (tracked files)\n" + df.output
         + (df.dropped > 0 ? "\n[diff truncated: " + String (df.dropped) + " bytes dropped]\n" : String());
}

static void snapshot (const File& dir, std::map<String, String>& out)
{
    for (const auto& e : RangedDirectoryIterator (dir, true, "*", File::findFiles))
    {
        auto rel = e.getFile().getRelativePathFrom (dir).replace ("\\", "/");
        if (rel.startsWith (".git/") || rel.contains ("/target/") || rel.startsWith ("target/")
            || rel.contains ("node_modules/") || rel.startsWith ("build/") || rel.contains ("/build/"))
            continue;
        out[rel] = String (e.getFileSize()) + ":" + String (e.getModificationTime().toMilliseconds());
        if (out.size() > 20000) return;
    }
}

static int runJob (const RelayConfig& cfg, const PlannedJob& job, const String& approvalLine)
{
    auto outDir = cfg.clone.getChildFile ("relay/results/" + job.id);
    outDir.createDirectory();
    String stdoutText, stderrText;
    Array<var> stepRecords;
    std::map<String, String> before, after;
    snapshot (cfg.sandbox, before);
    auto started = Time::getCurrentTime();
    String status = "ok";

    int index = 0;
    for (auto& s : job.steps)
    {
        ++index;
        auto rec = new DynamicObject();
        rec->setProperty ("index", index);
        rec->setProperty ("action", s.action);
        rec->setProperty ("display", redact (s.display.replace (cfg.sandbox.getFullPathName(), "<sandbox>")));
        stdoutText << "\n===== step " << index << ": " << redact (s.display) << " =====\n";

        // Re-check the boundary right before acting (narrows, but does not remove, a TOCTOU window).
        String e; File recheck;
        auto relPath = (s.action == "exec" ? s.cwd : s.target).getRelativePathFrom (cfg.sandbox);
        if (! resolveInSandbox (cfg.sandbox, relPath == "." ? String() : relPath, s.action == "write-file", recheck, e))
        { stderrText << "step " << index << " boundary re-check failed: " << e << "\n"; status = "rejected"; stepRecords.add (var (rec)); break; }

        bool ok = true;
        if (s.action == "exec")
        {
            auto r = runProcess (s.argv, s.cwd, job.timeoutSeconds * 1000, cfg.outputCapBytes);
            stdoutText << redact (r.output);
            if (r.dropped > 0) stdoutText << "\n[output truncated: " << r.dropped << " bytes dropped]\n";
            rec->setProperty ("exitCode", r.exitCode);
            rec->setProperty ("timedOut", r.timedOut);
            rec->setProperty ("started", r.started);
            ok = r.started && ! r.timedOut && r.exitCode == 0;
            if (! r.started) stderrText << "step " << index << ": could not start process\n";
            if (r.timedOut)  stderrText << "step " << index << ": timed out after " << job.timeoutSeconds << " s and was killed\n";
        }
        else if (s.action == "read-file")
        {
            if (! s.target.existsAsFile()) { ok = false; stderrText << "step " << index << ": file not found\n"; }
            else if (s.target.getSize() > cfg.outputCapBytes) { ok = false; stderrText << "step " << index << ": file larger than output cap\n"; }
            else stdoutText << redact (s.target.loadFileAsString());
        }
        else if (s.action == "write-file")
        {
            s.target.getParentDirectory().createDirectory();
            ok = s.target.replaceWithText (s.content, false, false, "\n");
            stdoutText << (ok ? "written\n" : "write failed\n");
        }
        else if (s.action == "list")
        {
            for (const auto& entry : RangedDirectoryIterator (s.target, false, "*", File::findFilesAndDirectories))
                stdoutText << (entry.isDirectory() ? "[dir]  " : "[file] ") << entry.getFile().getFileName()
                           << (entry.isDirectory() ? String() : "  " + String (entry.getFileSize()) + " B") << "\n";
        }
        rec->setProperty ("ok", ok);
        stepRecords.add (var (rec));
        if (! ok) { status = "failed"; break; }
        if (stopRequested) { status = "stopped"; stderrText << "stopped by kill switch\n"; break; }
    }

    snapshot (cfg.sandbox, after);
    Array<var> changed;
    for (auto& [k, v] : after)  if (! before.count (k) || before[k] != v) changed.add (k + (before.count (k) ? " (modified)" : " (added)"));
    for (auto& [k, v] : before) if (! after.count (k)) changed.add (k + " (removed)");

    auto summary = new DynamicObject();
    summary->setProperty ("id", job.id);
    summary->setProperty ("jobSha256", job.sha256);
    summary->setProperty ("status", status);
    summary->setProperty ("approval", approvalLine);
    summary->setProperty ("approvedBy", cfg.approver);
    summary->setProperty ("network", job.network);
    summary->setProperty ("startedAt", started.toISO8601 (true));
    summary->setProperty ("finishedAt", Time::getCurrentTime().toISO8601 (true));
    summary->setProperty ("agentVersion", agentVersion);
    summary->setProperty ("steps", stepRecords);
    summary->setProperty ("changedFiles", changed);
    summary->setProperty ("note", "stdout.txt holds the combined stdout+stderr of the commands (juce::ChildProcess merges them); stderr.txt holds relay-agent errors.");

    outDir.getChildFile ("stdout.txt").replaceWithText (stdoutText);
    outDir.getChildFile ("stderr.txt").replaceWithText (stderrText.isEmpty() ? String ("(no relay errors)\n") : stderrText);
    outDir.getChildFile ("diff.patch").replaceWithText (redact (sandboxGitDiff (cfg)));
    outDir.getChildFile ("summary.json").replaceWithText (JSON::toString (var (summary)));
    std::cout << "Batch " << job.id << " finished: " << status << "\n";
    return status == "ok" ? 0 : 1;
}

static bool publishResults (const RelayConfig& cfg, const String& id, const String& approvalLine, String& error)
{
    auto branch = "relay/results-" + id;
    auto log = cfg.clone.getChildFile ("relay/approvals.log");
    auto results = cfg.clone.getChildFile ("relay/results/" + id);

    if (git (cfg, { "checkout", "--quiet", "-B", branch }).exitCode != 0) { error = "could not create branch " + branch; return false; }
    log.appendText (approvalLine + "\tresults=" + branch + "\n", false, false, "\n");
    git (cfg, { "add", "--", "relay/approvals.log", "relay/results/" + id });
    auto c = git (cfg, { "commit", "--quiet", "-m", "relay: results for " + id + " (approved locally by " + cfg.approver + ")" });
    bool ok = c.exitCode == 0;
    if (ok && cfg.push)
    {
        auto p = git (cfg, { "push", "--quiet", "origin", branch }, 180000); // uses Loso's own Git Credential Manager; no token in the repo
        if (p.exitCode != 0) { ok = false; error = "push failed: " + redact (p.output); }
    }
    if (! ok && error.isEmpty()) error = "commit failed: " + redact (c.output);
    git (cfg, { "checkout", "--quiet", cfg.branch });
    // Leave the clone clean for the next pull; the results live on the results branch.
    git (cfg, { "reset", "--quiet", "--hard", "origin/" + cfg.branch });
    return ok;
}

static bool killSwitchOn (const RelayConfig& cfg)
{
    return stopRequested || cfg.stateDir.getChildFile ("STOP").exists() || cfg.clone.getChildFile ("relay/PAUSE").exists();
}

static int cmdRunOnce (const RelayConfig& cfg)
{
    Allowlist allow; String error;
    if (killSwitchOn (cfg)) { std::cout << "Kill switch on (STOP file or relay/PAUSE) - not running.\n"; return 0; }
    if (! pullMain (cfg, error)) { std::cerr << error << "\n"; return 2; }
    if (killSwitchOn (cfg)) { std::cout << "relay/PAUSE present on main - not running.\n"; return 0; }
    if (! loadAll (cfg, allow, error)) { std::cerr << error << "\n"; return 2; }
    cfg.stateDir.getChildFile ("done").createDirectory();

    auto pending = cfg.clone.getChildFile ("relay/jobs/pending");
    for (const auto& e : RangedDirectoryIterator (pending, false, "*.json", File::findFiles))
    {
        auto f = e.getFile();
        auto id = f.getFileNameWithoutExtension();
        if (! isValidJobId (id) || doneMarker (cfg, id).exists()) continue;
        if (f.isSymbolicLink()) { std::cerr << id << ": job file is a link - skipped\n"; continue; }

        PlannedJob job;
        if (! planJob (f, allow, cfg, job, error)) { std::cout << id << ": REJECTED - " << error << "\n"; continue; }
        auto approval = findApproval (cfg, id, job.sha256);
        if (approval.isEmpty()) { std::cout << id << ": waiting for approval -> LosoRelay --approve " << id << "\n"; continue; }

        std::cout << id << ": approved by " << cfg.approver << " at " << StringArray::fromTokens (approval, "\t", "")[2] << ", running...\n";
        runJob (cfg, job, approval);
        doneMarker (cfg, id).create();
        if (! publishResults (cfg, id, approval, error)) std::cerr << id << ": " << error << "\n";
        else std::cout << id << ": results " << (cfg.push ? "pushed to" : "committed locally on") << " relay/results-" << id << "\n";
        if (killSwitchOn (cfg)) break;
    }
    return 0;
}

class WatchThread : public Thread
{
public:
    explicit WatchThread (const RelayConfig& c) : Thread ("relay-watch"), cfg (c) {}
    void run() override
    {
        while (! threadShouldExit() && ! stopRequested)
        {
            cmdRunOnce (cfg);
            for (int i = 0; i < cfg.pollSeconds * 4 && ! threadShouldExit() && ! stopRequested; ++i) wait (250);
        }
    }
    const RelayConfig& cfg;
};

//==============================================================================
int main (int argc, char* argv[])
{
    std::signal (SIGINT, [] (int) { stopRequested = true; });
    StringArray args;
    for (int i = 1; i < argc; ++i) args.add (String::fromUTF8 (argv[i]));

    auto valueOf = [&] (const String& flag) { auto i = args.indexOf (flag); return i >= 0 ? args[i + 1] : String(); };
    auto cfgPath = valueOf ("--config");
    if (cfgPath.isEmpty() || args.size() < 3)
    {
        std::cout << "LosoRelay " << agentVersion << " (DRAFT)\n"
                     "usage: LosoRelay --config <relay-config.json> (--plan <id> | --approve <id> | --run-once | --watch) [--no-push]\n";
        return 64;
    }

    RelayConfig cfg; String error;
    if (! RelayConfig::load (File::getCurrentWorkingDirectory().getChildFile (cfgPath), cfg, error)) { std::cerr << error << "\n"; return 2; }
    if (args.contains ("--no-push")) cfg.push = false;
    if (cfg.programs["git"].isEmpty()) { std::cerr << "config: programs.git is required\n"; return 2; }

    if (args.contains ("--plan"))    return cmdPlan (cfg, valueOf ("--plan"));
    if (args.contains ("--approve")) return cmdApprove (cfg, valueOf ("--approve"));
    if (args.contains ("--run-once")) return cmdRunOnce (cfg);
    if (args.contains ("--watch"))
    {
        std::cout << "Watching " << cfg.clone.getFullPathName() << " (" << cfg.branch << ") every " << cfg.pollSeconds
                  << " s. Ctrl+C or create " << cfg.stateDir.getChildFile ("STOP").getFullPathName() << " to stop.\n";
        WatchThread w (cfg);
        w.startThread();
        while (w.isThreadRunning() && ! stopRequested && ! cfg.stateDir.getChildFile ("STOP").exists()) Thread::sleep (500);
        stopRequested = true;
        w.stopThread (10000);
        return 0;
    }
    std::cerr << "unknown command\n";
    return 64;
}
