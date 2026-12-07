// Unit tests for the relay allowlist + sandbox boundary logic (platform-neutral parts).
#include "RelayCore.h"
#include <iostream>

using namespace juce;
using namespace loso;

static int passed = 0, failed = 0;

static void expect (bool cond, const String& name, const String& detail = {})
{
    if (cond) ++passed; else ++failed;
    std::cout << (cond ? "PASS  " : "FAIL  ") << name << (detail.isNotEmpty() ? "   [" + detail + "]" : String()) << "\n";
}

int main (int argc, char* argv[])
{
    // Allowlist path: first arg, else ../allowlist.json relative to the source tree.
    File allowFile = argc > 1 ? File (String (argv[1])) : File (String (__FILE__)).getParentDirectory().getSiblingFile ("allowlist.json");
    auto tmp = File::createTempFile ("losorelay-test");
    tmp.createDirectory();
    auto sandbox = tmp.getChildFile ("sandbox");  sandbox.createDirectory();
    auto outside = tmp.getChildFile ("outside");  outside.createDirectory();
    auto bin = tmp.getChildFile ("bin");          bin.createDirectory();
    sandbox.getChildFile ("app").createDirectory();
    sandbox.getChildFile ("app/README.md").replaceWithText ("hello");
    outside.getChildFile ("secret.txt").replaceWithText ("nope");

    // Links that escape the sandbox (on Windows these would be symlinks/junctions).
    // Windows needs Developer Mode or admin to create symlinks; if that fails, those cases are SKIPPED (not passed).
    const bool linksMade = outside.createSymbolicLink (sandbox.getChildFile ("escape-dir"), true)
                        && outside.getChildFile ("secret.txt").createSymbolicLink (sandbox.getChildFile ("escape-file.txt"), true);
    if (! linksMade) std::cout << "SKIP  symlink escape cases (could not create symlinks on this machine)\n";

    RelayConfig cfg;
    cfg.sandbox = sandbox;
    for (auto p : { "git", "cargo", "node", "npmCli", "cmake", "ctest" })
    {
       #if JUCE_WINDOWS
        const String ext = ".exe";
       #else
        const String ext;
       #endif
        auto f = bin.getChildFile (String (p) + (String (p) == "npmCli" ? String (".js") : ext));
        f.replaceWithText ("stub");
        cfg.programs.set (p, f.getFullPathName());
    }

    Allowlist allow; String err;
    expect (allow.loadFromFile (allowFile, err), "allowlist.json loads", err);

    auto ok = [&] (const String& prog, StringArray a, bool network = false) {
        StringArray argvOut; String e;
        bool r = allow.planExec (prog, a, network, cfg, argvOut, e);
        expect (r, "ALLOW  " + prog + " " + a.joinIntoString (" "), r ? argvOut.joinIntoString (" ").fromLastOccurrenceOf (bin.getFullPathName(), false, false) : e);
        return argvOut;
    };
    auto no = [&] (const String& prog, StringArray a) {
        StringArray argvOut; String e;
        bool r = allow.planExec (prog, a, false, cfg, argvOut, e);
        expect (! r, "REJECT " + prog + " " + a.joinIntoString (" ").replace ("\n", "\\n").replace ("\r", "\\r"), e);
    };

    // ---- allowed ----
    ok ("git", { "status" });
    ok ("git", { "status", "--short" });
    ok ("git", { "diff", "--stat" });
    ok ("git", { "log", "--oneline", "-n", "5" });
    ok ("git", { "add", "src/main.cpp" });
    ok ("git", { "commit", "-m", "relay test commit" });
    ok ("git", { "checkout", "-b", "echo/experiment" });
    ok ("git", { "branch", "--list" });
    ok ("git", { "restore", "src/main.cpp" });
    auto cc = ok ("cargo", { "check" });
    expect (cc.contains ("--offline"), "cargo check gets --offline forced");
    ok ("cargo", { "build", "--release" });
    ok ("cargo", { "test", "--frozen" });
    ok ("cargo", { "fmt", "--check" });
    ok ("cargo", { "clippy", "--all-targets" });
    ok ("cargo", { "tauri", "build" });
    auto nr = ok ("npm", { "run", "build" });
    expect (nr.size() >= 2 && nr[1].endsWith ("npmCli.js"), "npm runs as node + npm-cli.js (never npm.cmd)");
    expect (nr.contains ("--offline"), "npm run gets --offline forced");
    ok ("npm", { "ci" });
    ok ("npm", { "test" });
    ok ("cmake", { "--build", "build", "--config", "Release" });
    ok ("ctest", { "--test-dir", "build" });
    auto gs = ok ("git", { "status" });
    expect (gs.contains ("protocol.allow=never") && gs.contains ("core.hooksPath=__loso_relay_no_hooks__"), "git gets network-off + no-hooks prefix");

    // ---- rejected: programs / subcommands ----
    no ("powershell", { "-c", "whoami" });
    no ("cmd", { "/c", "dir" });
    no ("pwsh", { "-Command", "Get-ChildItem" });
    no ("winget", { "install", "x" });
    no ("choco", { "install", "x" });
    no ("msiexec", { "i", "x.msi" });
    no ("reg", { "add", "HKCU" });
    no ("curl", { "https" });
    no ("git", { "push" });
    no ("git", { "push", "origin", "main" });
    no ("git", { "remote", "add", "x", "y" });
    no ("git", { "config", "--global", "user.name", "x" });
    no ("git", { "credential", "fill" });
    no ("git", { "clone", "evil" });
    no ("git", { "fetch" });
    no ("git", { "pull" });
    no ("git", { "checkout", "main" });
    no ("git", { "commit" });
    no ("git", { "commit", "--no-verify", "-m", "x" });
    no ("git", { "status", "-c", "core.pager=calc" });
    no ("git", { "status", "-ccore.pager=calc" });
    no ("git", { "diff", "--ext-diff" });
    no ("git", { "add", "-p" });
    no ("git", { "branch", "-D", "main" });
    no ("git", { "log", "--output=../x" });
    no ("git", { "diff", "--git-dir=../x" });
    no ("cargo", { "install", "ripgrep" });
    no ("cargo", { "publish" });
    no ("cargo", { "login" });
    no ("cargo", { "+nightly", "build" });
    no ("cargo", { "build", "--config", "build.rustc=x" });
    no ("cargo", { "build", "--config=build.rustc=x" });
    no ("cargo", { "build", "-Zunstable-options" });
    no ("cargo", { "build", "--manifest-path", "x" });
    no ("cargo", { "tauri", "signer" });
    no ("cargo", { "tauri" });
    no ("npm", { "install", "left-pad" });
    no ("npm", { "i", "left-pad" });
    no ("npm", { "exec", "x" });
    no ("npm", { "publish" });
    no ("npm", { "run" });
    no ("npm", { "run", "--prefix", "x" });
    no ("npm", { "ci", "--registry=x" });
    no ("npm", { "run", "build", "--script-shell=cmd" });
    no ("npx", { "anything" });
    no ("cmake", { "-P", "script.cmake" });
    no ("cmake", { "-E", "rm", "-rf", "x" });
    no ("cmake", { "-S", ".", "-B", "build" });
    no ("cmake", { "--build", "build", "-D", "X=1" });
    no ("cmake", { "--install", "build" });
    no ("ctest", { "-S", "x.cmake" });
    no ("git", {});

    // ---- rejected: injection / traversal / absolute ----
    no ("git", { "status;", "calc" });
    no ("git", { "status", "&&", "calc" });
    no ("git", { "status", "|", "calc" });
    no ("git", { "status", ">", "out.txt" });
    no ("git", { "status", "`calc`" });
    no ("git", { "status", "$(calc)" });
    no ("git", { "log", "%USERPROFILE%" });
    no ("git", { "log", "$env:USERPROFILE" });
    no ("npm", { "run", "build^&calc" });
    no ("npm", { "run", "build\"&calc" });
    no ("npm", { "run", "build\ncalc" });
    no ("npm", { "run", "build\rcalc" });
    no ("git", { "add", "../outside/secret.txt" });
    no ("git", { "add", "..\\outside\\secret.txt" });
    no ("git", { "add", "src/../../x" });
    no ("git", { "add", "C:\\Windows\\System32" });
    no ("git", { "add", "/etc/passwd" });
    no ("git", { "add", "\\\\server\\share" });
    no ("git", { "add", "~/x" });
    no ("git", { "add", "*" });
    no ("git", { "commit", "-m", String::fromUTF8 ("smart \xe2\x80\x9cquotes\xe2\x80\x9d") });
    no ("git", { "add", "file.txt:stream" });

    // ---- sandbox paths ----
    auto path = [&] (const String& rel, bool forWrite, bool expectOk) {
        File f; String e;
        bool r = resolveInSandbox (sandbox, rel, forWrite, f, e);
        expect (r == expectOk, String (expectOk ? "PATH OK   " : "PATH DENY ") + (forWrite ? "(write) " : "(read)  ") + rel, r ? f.getRelativePathFrom (sandbox) : e);
    };
    path ("app/README.md", false, true);
    path ("app/new/notes.txt", true, true);
    path (".", false, true);
    path ("", false, true);
    path ("app\\README.md", false, true);
    path ("../outside/secret.txt", false, false);
    path ("app/../../outside", false, false);
    path ("/etc/passwd", false, false);
    path ("C:\\Windows\\win.ini", false, false);
    path ("C:/Windows/win.ini", false, false);
    path ("\\\\server\\share\\x", false, false);
    path ("~/secret", false, false);
    if (linksMade)
    {
        path ("escape-dir/secret.txt", false, false);
        path ("escape-dir", false, false);
        path ("escape-file.txt", false, false);
    }
    path ("app/README.md:hidden", true, false);
    path ("app/CON", true, false);
    path ("app/nul.txt", true, false);
    path ("app/trailingdot.", true, false);
    path ("app/trailingspace ", true, false);
    path (".git/hooks/pre-commit", true, false);
    path ("app/.GIT/config", true, false);
    path (".git/HEAD", false, true);
    path ("app/%USERPROFILE%", true, false);
    path (".", true, false);

    // ---- job ids, redaction, sensitive names ----
    expect (isValidJobId ("EXAMPLE-0001"), "job id EXAMPLE-0001 valid");
    expect (! isValidJobId ("../../x"), "job id ../../x invalid");
    expect (! isValidJobId ("a;b"), "job id a;b invalid");
    expect (! isValidJobId ("x"), "job id too short invalid");
    for (auto n : { ".env", ".env.local", "server.key", "cert.pem", "id_rsa", ".npmrc", ".git-credentials" })
        expect (isSensitiveFileName (n), String ("sensitive name: ") + n);
    expect (! isSensitiveFileName ("main.cpp"), "main.cpp not sensitive");

    auto red = redact ("token ghp_abcdefghijklmnopqrstuvwxyz0123 and github_pat_11AAAAAAAAAAAAAAAAAAAAAA_bbbbbbbb\n"
                       "OPENAI sk-proj-abcdefghijklmnopqrstuvwx hf_abcdefghijklmnopqrstuvwxyz AKIAABCDEFGHIJKLMNOP\n"
                       "password = hunter22 API_KEY: abc123xyz Authorization: Bearer abcdefghijklmnopqrstuvwxyz\n"
                       "https://user:pass@github.com/x\n-----BEGIN OPENSSH PRIVATE KEY-----\nAAAA\n-----END OPENSSH PRIVATE KEY-----\nok line");
    for (auto leak : { "ghp_abc", "github_pat_11", "sk-proj", "hf_abc", "AKIAABC", "hunter22", "abc123xyz", "Bearer abcdef", "user:pass", "AAAA" })
        expect (! red.contains (leak), String ("redacts ") + leak);
    expect (red.contains ("ok line"), "redaction keeps normal text");

    // ---- whole-job planning ----
    auto jobDir = tmp.getChildFile ("jobs"); jobDir.createDirectory();
    auto job = jobDir.getChildFile ("TEST-0001.json");
    job.replaceWithText (R"J({"schema":1,"id":"TEST-0001","submittedBy":"Echo (Grok)","network":false,
      "steps":[{"action":"exec","program":"git","args":["status"],"cwd":"app"},
               {"action":"exec","program":"cargo","args":["check"],"cwd":"app"},
               {"action":"read-file","path":"app/README.md"},
               {"action":"write-file","path":"app/out.txt","content":"hi"},
               {"action":"list","path":"app"}]})J");
    PlannedJob pj;
    expect (planJob (job, allow, cfg, pj, err), "job TEST-0001 plans", err);
    expect (pj.sha256.length() == 64, "job sha256 computed", pj.sha256);

    auto bad = [&] (const String& id, const String& body, const String& name) {
        auto f = jobDir.getChildFile (id + ".json"); f.replaceWithText (body);
        PlannedJob p; String e;
        expect (! planJob (f, allow, cfg, p, e), "JOB REJECT " + name, e);
    };
    bad ("BAD-0001", R"J({"schema":1,"id":"BAD-0001","steps":[{"action":"exec","program":"git","args":"status && calc"}]})", "command string instead of args array");
    bad ("BAD-0002", R"J({"schema":1,"id":"BAD-0002","steps":[{"action":"exec","program":"git","args":["status"],"cwd":"../outside"}]})", "cwd outside sandbox");
    bad ("BAD-0003", R"J({"schema":1,"id":"BAD-0003","network":true,"steps":[{"action":"exec","program":"npm","args":["ci"]}]})", "network job while allowNetworkJobs=false");
    bad ("BAD-0004", R"J({"schema":1,"id":"OTHER-ID","steps":[{"action":"list","path":"."}]})", "id does not match file name");
    bad ("BAD-0005", R"J({"schema":1,"id":"BAD-0005","steps":[{"action":"delete","path":"app"}]})", "unknown action");
    bad ("BAD-0006", R"J({"schema":1,"id":"BAD-0006","steps":[{"action":"read-file","path":"app/.env"}]})", "read .env");
    if (linksMade) bad ("BAD-0007", R"J({"schema":1,"id":"BAD-0007","steps":[{"action":"write-file","path":"escape-dir/x.txt","content":"x"}]})", "write through symlink");
    bad ("BAD-0008", R"J({"schema":2,"id":"BAD-0008","steps":[{"action":"list","path":"."}]})", "wrong schema");
    bad ("BAD-0009", R"J(not json)J", "not JSON");

    tmp.deleteRecursively();
    std::cout << "\n" << passed << " passed, " << failed << " failed\n";
    return failed == 0 ? 0 : 1;
}
