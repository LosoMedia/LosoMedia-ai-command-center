// Loso Relay - core validation logic. DRAFT - see relay/README.md.
#include "RelayCore.h"
#include <regex>

namespace loso
{
using namespace juce;

//==============================================================================
static File fileFromConfig (const var& v, const char* key)
{
    auto s = v.getProperty (key, {}).toString();
    return s.isEmpty() ? File() : File (s);
}

bool RelayConfig::load (const File& f, RelayConfig& out, String& error)
{
    auto v = JSON::parse (f.loadFileAsString());
    if (! v.isObject()) { error = "config is not a JSON object: " + f.getFullPathName(); return false; }

    out.sandbox       = fileFromConfig (v, "sandbox");
    out.clone         = fileFromConfig (v, "clone");
    out.stateDir      = fileFromConfig (v, "stateDir");
    out.allowlistFile = fileFromConfig (v, "allowlist");
    out.approver      = v.getProperty ("approver", "Loso Jones").toString();
    out.branch        = v.getProperty ("branch", "main").toString();
    out.pollSeconds   = jlimit (15, 3600, (int) v.getProperty ("pollSeconds", 60));
    out.stepTimeoutSeconds = jlimit (5, 7200, (int) v.getProperty ("stepTimeoutSeconds", 900));
    out.outputCapBytes = jlimit (4096, 8 * 1024 * 1024, (int) v.getProperty ("outputCapBytes", 262144));
    out.allowNetworkJobs = (bool) v.getProperty ("allowNetworkJobs", false);
    out.push = (bool) v.getProperty ("push", true);

    if (auto* p = v.getProperty ("programs", {}).getDynamicObject())
        for (auto& prop : p->getProperties())
            out.programs.set (prop.name.toString(), prop.value.toString());

    for (auto* d : { &out.sandbox, &out.clone, &out.stateDir })
        if (*d == File() || ! d->isDirectory()) { error = "config: sandbox/clone/stateDir must be existing folders"; return false; }

    if (out.sandbox.isSymbolicLink()) { error = "config: sandbox itself is a link/junction - refusing"; return false; }
    if (out.sandbox.isAChildOf (out.clone) || out.clone.isAChildOf (out.sandbox) || out.sandbox == out.clone)
    { error = "config: sandbox and repo clone must be separate folders"; return false; }
    if (out.stateDir.isAChildOf (out.sandbox) || out.stateDir.isAChildOf (out.clone))
    { error = "config: stateDir must be outside the sandbox and the clone"; return false; }
    if (out.allowlistFile.isAChildOf (out.clone) || out.allowlistFile.isAChildOf (out.sandbox))
    { error = "config: allowlist must be a LOCAL pinned copy, not the repo or sandbox file"; return false; }
    return true;
}

//==============================================================================
bool Allowlist::loadFromJson (const String& json, String& error)
{
    root = JSON::parse (json);
    if (! root.isObject() || ! root.getProperty ("programs", {}).isObject())
    { error = "allowlist: bad JSON"; return false; }

    maxArgs       = (int) root.getProperty ("maxArgs", 32);
    maxArgLength  = (int) root.getProperty ("maxArgLength", 400);
    maxSteps      = (int) root.getProperty ("maxSteps", 20);
    maxWriteBytes = (int) root.getProperty ("maxWriteBytes", 524288);
    forbiddenChars = root.getProperty ("forbiddenChars", ";|&<>`$%^\"'!*?(){}[]:").toString();
    return true;
}

bool Allowlist::loadFromFile (const File& f, String& error)
{
    if (! f.existsAsFile()) { error = "allowlist not found: " + f.getFullPathName(); return false; }
    return loadFromJson (f.loadFileAsString(), error);
}

static bool hasTraversal (const String& s)
{
    auto parts = StringArray::fromTokens (s.replaceCharacter ('\\', '/'), "/", "");
    for (auto& p : parts)
        if (p.trim() == "..") return true;
    return false;
}

bool Allowlist::checkArg (const String& arg, String& error) const
{
    if (arg.isEmpty())                  { error = "empty argument"; return false; }
    if (arg.length() > maxArgLength)    { error = "argument too long"; return false; }

    for (auto c : arg)
    {
        if (c < 0x20 || c == 0x7f)      { error = "control character in argument"; return false; }
        if (forbiddenChars.containsChar (c)) { error = "forbidden character '" + String::charToString (c) + "' in argument: " + arg; return false; }
        if (c > 0x7e)                   { error = "non-ASCII character in argument (homoglyph/quote smuggling guard)"; return false; }
    }
    if (arg.startsWithChar ('/') || arg.startsWithChar ('\\')) { error = "absolute or UNC path not allowed: " + arg; return false; }
    if (arg.startsWithChar ('~'))       { error = "home-relative path not allowed: " + arg; return false; }
    if (arg.startsWithChar ('+'))       { error = "toolchain override (+...) not allowed: " + arg; return false; }
    if (hasTraversal (arg))             { error = "path traversal ('..') not allowed: " + arg; return false; }
    return true;
}

static bool flagMatches (const String& arg, const String& deny)
{
    if (arg == deny || arg.startsWith (deny + "=")) return true;
    // short flags with attached values, e.g. -Zfoo, -cfoo, -Cdir
    if (deny.length() == 2 && deny[0] == '-' && deny[1] != '-' && arg.length() > 2
        && arg[0] == '-' && arg[1] == deny[1])
        return true;
    return false;
}

static StringArray toStringArray (const var& v)
{
    StringArray out;
    if (auto* a = v.getArray())
        for (auto& x : *a) out.add (x.toString());
    return out;
}

bool Allowlist::planExec (const String& program, const StringArray& args, bool network,
                          const RelayConfig& cfg, StringArray& argv, String& error) const
{
    auto prog = root.getProperty ("programs", {}).getProperty (Identifier (program.isEmpty() ? "_" : program), {});
    if (! prog.isObject())              { error = "program not on allowlist: " + program; return false; }
    if (args.isEmpty())                 { error = program + ": a subcommand is required"; return false; }
    if (args.size() > maxArgs)          { error = "too many arguments"; return false; }

    for (auto& a : args)
        if (! checkArg (a, error)) return false;

    auto sub = args[0];
    auto subRule = prog.getProperty ("subcommands", {}).getProperty (Identifier (sub), var::undefined());
    if (subRule.isUndefined() || subRule.isVoid())
    { error = program + ": subcommand not allowed: " + sub; return false; }

    auto requireNext = toStringArray (subRule.getProperty ("requireNext", {}));
    if (! requireNext.isEmpty() && (args.size() < 2 || ! requireNext.contains (args[1])))
    { error = program + " " + sub + ": next argument must be one of " + requireNext.joinIntoString ("|"); return false; }

    if ((bool) subRule.getProperty ("requireNextNonFlag", false) && (args.size() < 2 || args[1].startsWithChar ('-')))
    { error = program + " " + sub + ": a name/path argument is required"; return false; }

    auto requireAny = toStringArray (subRule.getProperty ("requireOneOf", {}));
    if (! requireAny.isEmpty())
    {
        bool found = false;
        for (auto& a : args) for (auto& r : requireAny) if (flagMatches (a, r)) found = true;
        if (! found) { error = program + " " + sub + ": requires one of " + requireAny.joinIntoString (", "); return false; }
    }

    auto deny = toStringArray (prog.getProperty ("denyFlags", {}));
    deny.addArray (toStringArray (subRule.getProperty ("denyFlags", {})));
    for (int i = 1; i < args.size(); ++i)
        if (args[i].startsWithChar ('-'))
            for (auto& d : deny)
                if (flagMatches (args[i], d)) { error = program + ": flag not allowed: " + args[i]; return false; }

    // Resolve the real executable from LOCAL config only (never from the job).
    auto launcher = prog.getProperty ("launcher", program).toString();
    auto exePath = cfg.programs[launcher];
    if (exePath.isEmpty())              { error = program + ": no local path configured for '" + launcher + "'"; return false; }
    File exe (exePath);
    if (! exe.existsAsFile())           { error = program + ": configured executable not found: " + exePath; return false; }
   #if JUCE_WINDOWS
    // .cmd/.bat would be re-parsed by cmd.exe (BatBadBut class of bugs). Only real .exe files.
    if (! exe.hasFileExtension (".exe")) { error = program + ": only .exe launchers allowed on Windows"; return false; }
   #endif

    argv.clear();
    argv.add (exe.getFullPathName());
    for (auto& extra : toStringArray (prog.getProperty ("launcherArgsFromConfig", {})))
    {
        auto p = cfg.programs[extra];
        if (p.isEmpty() || ! File (p).existsAsFile()) { error = program + ": missing local path for " + extra; return false; }
        argv.add (File (p).getFullPathName());
    }
    argv.addArray (toStringArray (prog.getProperty ("prefixArgs", {})));
    argv.add (sub);
    if (! network && (bool) subRule.getProperty ("offline", false))
        argv.addArray (toStringArray (prog.getProperty ("offlineArgs", {})));
    argv.addArray (toStringArray (subRule.getProperty ("autoArgs", {})));
    for (int i = 1; i < args.size(); ++i) argv.add (args[i]);
    return true;
}

//==============================================================================
static bool isWindowsReservedName (String part)
{
    part = part.upToFirstOccurrenceOf (".", false, false).toUpperCase();
    static const StringArray reserved { "CON", "PRN", "AUX", "NUL",
        "COM1","COM2","COM3","COM4","COM5","COM6","COM7","COM8","COM9",
        "LPT1","LPT2","LPT3","LPT4","LPT5","LPT6","LPT7","LPT8","LPT9" };
    return reserved.contains (part);
}

bool resolveInSandbox (const File& sandbox, const String& relPathIn, bool forWrite, File& out, String& error)
{
    auto rel = relPathIn;
    if (rel != rel.trim())                  { error = "leading/trailing whitespace not allowed in path"; return false; }
    if (rel.isEmpty() || rel == ".") { out = sandbox; return ! forWrite || (error = "cannot write to the sandbox root itself", false); }
    if (rel.length() > 260)                 { error = "path too long"; return false; }
    if (File::isAbsolutePath (rel) || rel.startsWithChar ('/') || rel.startsWithChar ('\\'))
    { error = "absolute path not allowed: " + rel; return false; }
    if (rel.containsChar (':'))             { error = "':' not allowed (drive letters / alternate data streams): " + rel; return false; }
    if (rel.startsWithChar ('~') || rel.containsAnyOf ("$%`*?<>|\""))
    { error = "special characters not allowed in path: " + rel; return false; }

    auto parts = StringArray::fromTokens (rel.replaceCharacter ('\\', '/'), "/", "");
    parts.removeEmptyStrings (false);
    for (auto& p : parts)
    {
        if (p == ".." || p == ".")          { error = "'.'/'..' segments not allowed: " + rel; return false; }
        if (p.endsWithChar ('.') || p.endsWithChar (' ') || p != p.trimStart())
        { error = "segments ending in '.' or space are not allowed (Windows normalisation): " + rel; return false; }
        if (isWindowsReservedName (p))      { error = "Windows device name not allowed: " + p; return false; }
        for (auto c : p) if (c < 0x20) { error = "control character in path"; return false; }
        if (forWrite && p.equalsIgnoreCase (".git")) { error = "writing inside .git is not allowed (hooks/config = code execution)"; return false; }
    }

    auto f = sandbox.getChildFile (parts.joinIntoString (File::getSeparatorString()));
    if (! f.isAChildOf (sandbox))           { error = "resolves outside the sandbox: " + rel; return false; }

    // Every existing component from the sandbox down must be a real file/folder, not a link/junction.
    for (auto c = f; c != sandbox && c.isAChildOf (sandbox); c = c.getParentDirectory())
        if (c.isSymbolicLink() || (c.exists() && c.getLinkedTarget() != c))
        { error = "symlink/junction/reparse point on path - refusing: " + c.getRelativePathFrom (sandbox); return false; }

    out = f;
    return true;
}

bool isValidJobId (const String& id)
{
    return id.length() >= 3 && id.length() <= 64
        && id.containsOnly ("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-")
        && ! id.startsWithChar ('-') && ! id.endsWithChar ('-');
}

String sha256OfFile (const File& f)
{
    return SHA256 (f).toHexString();
}

static String quoteForDisplay (const StringArray& argv)
{
    StringArray shown;
    for (int i = 0; i < argv.size(); ++i)
        shown.add (argv[i].containsChar (' ') ? "\"" + argv[i] + "\"" : argv[i]);
    return shown.joinIntoString (" ");
}

bool planJob (const File& jobFile, const Allowlist& allow, const RelayConfig& cfg, PlannedJob& out, String& error)
{
    if (! jobFile.existsAsFile())          { error = "job file not found"; return false; }
    if (jobFile.getSize() > 256 * 1024)    { error = "job file too large"; return false; }

    auto v = JSON::parse (jobFile.loadFileAsString());
    if (! v.isObject())                     { error = "job is not valid JSON"; return false; }
    if ((int) v.getProperty ("schema", 0) != 1) { error = "unsupported job schema (expected 1)"; return false; }

    out = {};
    out.id = v.getProperty ("id", {}).toString();
    if (! isValidJobId (out.id))            { error = "bad job id (A-Z a-z 0-9 '-' only, 3-64 chars)"; return false; }
    if (jobFile.getFileNameWithoutExtension() != out.id) { error = "job id must match its file name"; return false; }

    out.sha256 = sha256OfFile (jobFile);
    out.description = v.getProperty ("description", {}).toString().substring (0, 500);
    out.submittedBy = v.getProperty ("submittedBy", {}).toString().substring (0, 100);
    out.network = (bool) v.getProperty ("network", false);
    out.timeoutSeconds = jlimit (5, cfg.stepTimeoutSeconds, (int) v.getProperty ("timeoutSeconds", cfg.stepTimeoutSeconds));
    if (out.network && ! cfg.allowNetworkJobs)
    { error = "job asks for network access but allowNetworkJobs is off in the local config (Loso's call)"; return false; }

    auto* steps = v.getProperty ("steps", {}).getArray();
    if (steps == nullptr || steps->isEmpty()) { error = "job has no steps"; return false; }
    if (steps->size() > allow.maxSteps)     { error = "too many steps"; return false; }

    int index = 0;
    for (auto& s : *steps)
    {
        ++index;
        PlannedStep p;
        p.action = s.getProperty ("action", {}).toString();
        auto prefix = "step " + String (index) + ": ";

        if (p.action == "exec")
        {
            auto program = s.getProperty ("program", {}).toString();
            auto args = toStringArray (s.getProperty ("args", {}));
            if (! s.getProperty ("args", {}).isArray()) { error = prefix + "args must be a JSON array of strings (no command strings)"; return false; }
            String e;
            if (! resolveInSandbox (cfg.sandbox, s.getProperty ("cwd", ".").toString(), false, p.cwd, e)) { error = prefix + e; return false; }
            if (! p.cwd.isDirectory())          { error = prefix + "cwd is not an existing folder inside the sandbox"; return false; }
            if (! allow.planExec (program, args, out.network, cfg, p.argv, e)) { error = prefix + e; return false; }
            p.display = "[exec] (in sandbox/" + p.cwd.getRelativePathFrom (cfg.sandbox).replace ("\\", "/") + ") " + quoteForDisplay (p.argv);
        }
        else if (p.action == "read-file" || p.action == "write-file" || p.action == "list")
        {
            String e;
            bool forWrite = p.action == "write-file";
            if (! resolveInSandbox (cfg.sandbox, s.getProperty ("path", {}).toString(), forWrite, p.target, e)) { error = prefix + e; return false; }
            if (isSensitiveFileName (p.target.getFileName()))
            { error = prefix + "sensitive file name (.env, keys, credentials) - refusing"; return false; }
            if (forWrite)
            {
                p.content = s.getProperty ("content", {}).toString();
                if ((int) p.content.getNumBytesAsUTF8() > allow.maxWriteBytes) { error = prefix + "write content too large"; return false; }
            }
            p.display = "[" + p.action + "] sandbox/" + p.target.getRelativePathFrom (cfg.sandbox).replace ("\\", "/")
                      + (forWrite ? " (" + String ((int) p.content.getNumBytesAsUTF8()) + " bytes)" : String());
        }
        else
        {
            error = prefix + "unknown action '" + p.action + "' (allowed: exec, read-file, write-file, list)";
            return false;
        }
        out.steps.add (p);
    }
    return true;
}

//==============================================================================
bool isSensitiveFileName (const String& name)
{
    auto n = name.toLowerCase();
    return n.startsWith (".env") || n.endsWith (".key") || n.endsWith (".pem") || n.endsWith (".pfx")
        || n.endsWith (".p12") || n.startsWith ("id_rsa") || n.startsWith ("id_ed25519") || n.startsWith ("id_ecdsa")
        || n == ".npmrc" || n == ".git-credentials" || n == ".netrc" || n == "_netrc" || n.startsWith ("credentials")
        || n.endsWith (".kdbx") || n == "secrets.json";
}

String redact (const String& text)
{
    static const std::regex patterns[] = {
        std::regex (R"(-----BEGIN [A-Z ]*PRIVATE KEY-----[\s\S]*?-----END [A-Z ]*PRIVATE KEY-----)"),
        std::regex (R"(github_pat_[A-Za-z0-9_]{20,})"),
        std::regex (R"(gh[pousr]_[A-Za-z0-9]{20,})"),
        std::regex (R"(sk-[A-Za-z0-9_\-]{20,})"),
        std::regex (R"(xox[abprs]-[A-Za-z0-9\-]{10,})"),
        std::regex (R"(AKIA[0-9A-Z]{16})"),
        std::regex (R"(hf_[A-Za-z0-9]{20,})"),
        std::regex (R"(([Bb]earer|[Bb]asic)\s+[A-Za-z0-9._~+/=\-]{16,})"),
        std::regex (R"(((password|passwd|secret|token|api[_-]?key|client[_-]?secret)\s*[=:]\s*)[^\s'"]{4,})", std::regex::icase),
        std::regex (R"((https?://)[^/\s:@]+:[^/\s@]+@)"),
    };
    std::string s = text.toStdString();
    for (size_t i = 0; i < std::size (patterns); ++i)
    {
        const char* replacement = (i == 8) ? "$1[REDACTED]" : (i == 9) ? "$1[REDACTED]@" : "[REDACTED]";
        s = std::regex_replace (s, patterns[i], replacement);
    }
    return String (s);
}

} // namespace loso
