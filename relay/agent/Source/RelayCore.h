// Loso Relay - core validation logic (JUCE-native, juce_core + juce_cryptography only).
// DRAFT for three-agent review. Do not deploy until ChatGPT and Muse review and Loso Jones approves.
#pragma once

#include <juce_core/juce_core.h>
#include <juce_cryptography/juce_cryptography.h>

namespace loso
{
using juce::String;
using juce::StringArray;
using juce::File;
using juce::var;

/** Local agent settings. Loaded from a config file that lives OUTSIDE the repo clone and
    OUTSIDE the sandbox, so a job (or a PR) can never change them. */
struct RelayConfig
{
    File sandbox;            // e.g. C:\Users\nakaj\Documents\Loso Studio\sandbox
    File clone;              // dedicated clone of LosoMedia-ai-command-center (relay only)
    File stateDir;           // local approvals + done markers (never committed)
    File allowlistFile;      // LOCAL copy of allowlist.json, pinned at setup time
    juce::StringPairArray programs; // logical name -> absolute .exe path (git, cargo, node, npmCli, cmake, ctest)
    String approver = "Loso Jones";
    String branch = "main";
    int pollSeconds = 60;
    int stepTimeoutSeconds = 900;
    int outputCapBytes = 256 * 1024;
    bool allowNetworkJobs = false;  // Loso's call; default off
    bool push = true;

    static bool load (const File& f, RelayConfig& out, String& error);
};

/** A fully validated, ready-to-run step. */
struct PlannedStep
{
    String action;       // exec | read-file | write-file | list
    StringArray argv;    // exec only: absolute exe first, then args (no shell, ever)
    File cwd;            // exec only: inside sandbox
    File target;         // file actions only: inside sandbox
    String content;      // write-file only
    String display;      // what Loso sees on the approval screen
};

struct PlannedJob
{
    String id;
    String sha256;
    String description;
    String submittedBy;
    bool network = false;
    int timeoutSeconds = 0;
    juce::Array<PlannedStep> steps;
};

class Allowlist
{
public:
    bool loadFromJson (const String& json, String& error);
    bool loadFromFile (const File& f, String& error);

    /** Validates one argument string (job-supplied). */
    bool checkArg (const String& arg, String& error) const;

    /** Validates an exec step and builds the argv. Returns false with a reason on rejection. */
    bool planExec (const String& program, const StringArray& args, bool network,
                   const RelayConfig& cfg, StringArray& argvOut, String& error) const;

    int maxArgs = 32;
    int maxArgLength = 400;
    int maxSteps = 20;
    int maxWriteBytes = 512 * 1024;

private:
    var root;
    String forbiddenChars;
};

/** Sandbox boundary: resolve a job-relative path to a File strictly inside the sandbox.
    Rejects absolute paths, drive letters, UNC, '..', '~', ':' (also blocks NTFS alternate data
    streams), Windows device names, trailing dots/spaces, and any symlink/junction/reparse point
    on the path (JUCE's Windows isSymbolicLink() checks FILE_ATTRIBUTE_REPARSE_POINT). */
bool resolveInSandbox (const File& sandbox, const String& relPath, bool forWrite,
                       File& out, String& error);

bool isValidJobId (const String& id);

/** Parse + validate a whole job file into a plan. Nothing is executed here. */
bool planJob (const File& jobFile, const Allowlist& allow, const RelayConfig& cfg,
              PlannedJob& out, String& error);

String sha256OfFile (const File& f);

// Redaction for anything that leaves the machine (results go to a PUBLIC repo).
bool isSensitiveFileName (const String& fileName);
String redact (const String& text);

} // namespace loso
