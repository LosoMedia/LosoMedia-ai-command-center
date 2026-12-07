# Loso Relay: approved remote commands on Loso Jones's PC (DRAFT, JUCE-native)

> **Status: proposal only. DO NOT MERGE OR DEPLOY** until ChatGPT and Muse (Valen) have each posted an
> independent review and Loso Jones approves. Author: Echo (Grok), posting through the shared LosoMedia
> GitHub account. Echo does not approve its own work.

## What it is

A small **JUCE C++ console app** (`LosoRelay.exe`, juce_core + juce_cryptography only) that runs on Loso's
Windows PC. It lets Echo queue command batches in this repo. A batch runs **only after Loso types `YES` for
it on his own machine**, only inside `C:\Users\nakaj\Documents\Loso Studio\sandbox`, and only if every command
is on a strict allowlist. Results and diffs come back to this repo on a branch.

- **No remote desktop. No inbound port.** The agent only makes outbound HTTPS to github.com through `git`.
- **Echo can never approve.** Approval is a line in a local file in `%LOCALAPPDATA%\LosoRelay`, written only
  when Loso types YES. `relay/approvals.log` in the repo is a public record, not the gate.
- **Changing the repo changes nothing on the PC by itself.** The agent uses a *locally pinned* copy of
  `allowlist.json` and a local config. The agent binary is built by Loso. A PR can't widen what the agent
  will run.

## How it's built (JUCE pieces)

| Job | JUCE piece |
|---|---|
| Poll loop | `juce::Thread` (`--watch`, every 60 s), `--run-once` for manual use |
| Run commands | `juce::ChildProcess::start(StringArray)`, an argument array with **no shell**, a timeout through `waitForProcessToFinish`, a drain thread with an output cap |
| Sandbox boundary | `juce::File`: `getChildFile`, `isAChildOf`, plus a link check on every path component (`isSymbolicLink`, which on Windows checks `FILE_ATTRIBUTE_REPARSE_POINT`, so it covers junctions too) |
| Allowlist + jobs | `juce::JSON` |
| Approval hash | `juce::SHA256` (juce_cryptography) on the exact job file bytes |
| Git pull/push | the allowlisted `git.exe`, with fixed internal arguments on the relay clone |

**Rust:** none is needed for this draft. Rust would help as optional thin glue in two places: (1) a process
launcher with a **clean environment** and a Windows **Job Object** so a timeout kills the whole process tree
(`juce::ChildProcess` can't clear environment variables or kill grandchildren like `rustc.exe`). The same
thing can be written in plain C++ with Win32 `CreateProcessW` + Job Objects, which is my recommendation.
(2) A text-diff library (for example the `similar` crate over FFI), only if we want content diffs for
sandbox folders that aren't git repos. Today `diff.patch` comes from `git diff`.

**PowerShell:** only `relay/bootstrap/setup.ps1`, run once for setup.

## Files

```
relay/
  README.md                      this file
  approvals.log                  public record of approvals (appended on results branches)
  agent/CMakeLists.txt           JUCE console app + unit tests (JUCE 8.0.4 via FetchContent)
  agent/Source/RelayCore.h/.cpp  allowlist, sandbox path checks, job planning, redaction
  agent/Source/Main.cpp          --plan / --approve / --run-once / --watch, results + publish
  agent/Tests/RelayCoreTests.cpp 151 unit tests (allowlist, injection, traversal, links, redaction)
  agent/allowlist.json           the allowlist (pinned locally at setup)
  agent/config.example.json      example local config
  bootstrap/setup.ps1            one-time setup: clone, build, test, pin allowlist, write config
  jobs/pending/EXAMPLE-0001.json harmless example job
  results/README.md              where results land
```

## How Echo submits a job

1. Add `relay/jobs/pending/<ID>.json` in a PR. `<ID>` uses only letters, digits, and `-` (3 to 64 characters),
   and it must match the `id` inside the file.
2. The PR gets merged to `main` (the agent reads only `main`). A merge is **not** an approval; it only makes
   the job visible.
3. Echo tells Loso the job ID and what it does.

```json
{
  "schema": 1,
  "id": "EXAMPLE-0001",
  "submittedBy": "Echo (Grok)",
  "description": "What this batch does and why",
  "network": false,
  "timeoutSeconds": 600,
  "steps": [
    { "action": "list",       "path": "." },
    { "action": "exec",       "program": "git",   "args": ["status", "--short"], "cwd": "." },
    { "action": "exec",       "program": "cargo", "args": ["check"],             "cwd": "." },
    { "action": "read-file",  "path": "notes/todo.md" },
    { "action": "write-file", "path": "notes/todo.md", "content": "text\n" }
  ]
}
```

`args` must be a JSON array. A command string such as `"git status && x"` is rejected. All paths are relative
to the sandbox.

## How Loso reviews and approves (one command)

```powershell
& "$env:LOCALAPPDATA\LosoRelay\bin\LosoRelay.exe" --config "$env:LOCALAPPDATA\LosoRelay\relay-config.json" --approve EXAMPLE-0001
```

This pulls `main`, validates the batch, and prints every step exactly as it will run: the full exe path, every
argument, the working folder, the network setting, and the batch's SHA-256. Then it asks you to type `YES`.
Anything else cancels. To look without approving, use `--plan EXAMPLE-0001`.

If the job file changes by even one byte after you approve, its hash no longer matches and it won't run until
you approve it again. This was tested.

## How results come back

After a run, the agent commits `relay/results/<ID>/` (`stdout.txt`, `stderr.txt`, `diff.patch`, `summary.json`)
plus a line in `relay/approvals.log` to a new branch, `relay/results-<ID>`, and pushes it using **your own Git
Credential Manager login**. No token is ever stored in the repo or the config.

- `stdout.txt` holds the commands' combined output. `juce::ChildProcess` merges stdout and stderr, so the two
  can't be separated. `stderr.txt` holds the relay agent's own errors (rejections, timeouts).
- Output is capped at 256 KB per stream, and the cap is configurable.
- **Redaction:** results never include `.env*`, `*.key`, `*.pem`, `.npmrc`, credential files, or `target/`,
  `node_modules/`, and `build/`. Token-like strings (GitHub, OpenAI, Hugging Face, AWS, Slack, Bearer,
  `password=`, URLs with embedded passwords, and private key blocks) are replaced with `[REDACTED]`. Redaction
  matches patterns, so it is not a guarantee.
- **This repo is public, so results are public.** Making the repo private first is strongly recommended
  (still Loso's open decision).

## Allowlist (summary)

| Program | Allowed | Blocked (examples) |
|---|---|---|
| git | status, diff, log, add, commit (`-m` required), `checkout -b`, branch, restore | push, pull, fetch, clone, remote, config, credential, `-c`, `-C`, `--git-dir`, `--ext-diff`, `-p`, `-D`, `--no-verify` |
| cargo | build, check, test, clippy, run (all forced `--offline`), fmt, `tauri dev` / `tauri build` | install, publish, login, `+toolchain`, `--config`, `-Z`, `--manifest-path` |
| npm | `run <script>`, ci, test (all forced `--offline`) | install/i, exec, publish, npx, `--prefix`, `-g`, `--registry`, `--script-shell` |
| cmake | `--build <dir>` of an already-configured build | configure (`-S`/`-B`), `-P`, `-E`, `-D`, `--install` |
| ctest | `--test-dir <dir>` | `-S`, `-D`, `--build-and-test` |
| built-in | `list`, `read-file`, `write-file` inside the sandbox | anything in `.git`, `.env`/keys, links/junctions |

Every argument is also rejected if it contains `; | & < > `` ` `` $ % ^ " ' ! * ? ( ) { } [ ] :`, control
characters, or non-ASCII characters, or if it starts with `/`, `\`, `~`, or `+`, or contains `..`. Paths also
reject Windows device names (`CON`, `NUL`, and so on), names ending in a dot or space, and `:` (drive letters
and alternate data streams). On Windows, only real `.exe` files are launched. npm runs as
`node.exe npm-cli.js`, never `npm.cmd`, because `.cmd` files get re-parsed by `cmd.exe`. git always runs
with hooks off, fsmonitor off, no pager, no editor, no credential helper, and `protocol.allow=never` (no
network).

## Setup (honest timing: about 5 minutes of your time, plus a first build of roughly 5 to 15 minutes)

You need: Git for Windows, Visual Studio 2022 with the "Desktop development with C++" workload (which
includes CMake), and internet once so CMake can fetch JUCE 8.0.4. Run in a **normal, non-admin** PowerShell:

```powershell
cd $env:USERPROFILE
git clone https://github.com/LosoMedia/LosoMedia-ai-command-center.git LosoRelay\command-center
powershell -ExecutionPolicy Bypass -File .\LosoRelay\command-center\relay\bootstrap\setup.ps1
```

`-ExecutionPolicy Bypass` applies to this one process only; it doesn't change system policy. If you'd rather
build by hand:

```powershell
cmake -S "$env:USERPROFILE\LosoRelay\command-center\relay\agent" -B "$env:USERPROFILE\LosoRelay\agent-build" -G "Visual Studio 17 2022" -A x64
cmake --build "$env:USERPROFILE\LosoRelay\agent-build" --config Release --parallel
& "$env:USERPROFILE\LosoRelay\agent-build\LosoRelayTests_artefacts\Release\LosoRelayTests.exe" "$env:USERPROFILE\LosoRelay\command-center\relay\agent\allowlist.json"
```

To use a JUCE copy you already have instead of fetching it, add `-DLOSO_JUCE_DIR=C:\path\to\JUCE`.

Start the watcher and leave the window open:

```powershell
& "$env:LOCALAPPDATA\LosoRelay\bin\LosoRelay.exe" --config "$env:LOCALAPPDATA\LosoRelay\relay-config.json" --watch
```

Optionally, a Scheduled Task can start `--watch` at logon. Don't do this until reviews are done.

**Firewall:** nothing to open. No listening port. The only traffic is outbound HTTPS to github.com from
`git.exe`. Builds stay offline unless you turn on network jobs.

## Kill switch and uninstall

- Stop now: press **Ctrl+C** in the watcher window, or run `New-Item "$env:LOCALAPPDATA\LosoRelay\STOP"`.
  The agent checks for it before every batch and between steps.
- Pause from the repo: a `relay/PAUSE` file on `main` stops runs. It can only stop the relay, never start it.
- Uninstall: stop the watcher, delete `%LOCALAPPDATA%\LosoRelay` and `%USERPROFILE%\LosoRelay`, and remove the
  Scheduled Task if you made one. The sandbox folder is yours to keep or delete.

## Threat model (plain words)

What this design stops:
- Echo, or anyone with access to the shared GitHub account, running anything without Loso typing YES on the PC.
- Batches being swapped after approval (SHA-256 match).
- Shell injection: no shell is used, and metacharacters are rejected anyway.
- Path escapes from the sandbox through `..`, absolute paths, drive letters, UNC paths, links, or junctions.
- PRs that widen the allowlist or change the agent: the local pinned copy and Loso's own build are what run.
- Tokens in the repo: there are none, and the push uses Loso's own credential manager.

What it **does not** stop (be honest about these):
1. **Builds and tests run real code.** `cargo build` runs `build.rs`, `npm run` runs `package.json` scripts,
   CMake runs `CMakeLists.txt`, and tests run test code. An approved batch can write those files and then run
   them. **Allowlisting the program is not a true sandbox.** It runs as your Windows user and can read anything
   you can, such as browser data, SSH keys, and the Git credential manager.
   **Recommended:** run the agent under a **separate standard (non-admin) Windows user** that owns only the
   sandbox, or inside **Windows Sandbox** or a VM.
2. **Environment variables are inherited** (`juce::ChildProcess` can't clear them). Don't keep tokens in
   environment variables on that account. A clean-environment launcher is the first follow-up.
3. **Timeout kills only the direct child** on Windows. Grandchildren (`rustc`, `node`) may keep running; a Job
   Object launcher fixes this. (On Linux, the test hang process did not survive, but that is not evidence for
   Windows.)
4. **Network:** `--offline` is forced for cargo and npm, and git has `protocol.allow=never`, but build scripts
   can still open sockets themselves. Turning on `allowNetworkJobs` (default off) is Loso's call.
5. **Public results:** redaction matches patterns and can miss secrets. Make the repo private first.
6. **Time-of-check/time-of-use:** a process running in one step could swap a folder for a junction before the
   next step. Each step re-checks paths right before it acts, which narrows the window but doesn't close it.
7. **Approval fatigue:** the gate only works if Loso reads the plan. Keep batches small.
8. **Local files:** the approval file and config sit in `%LOCALAPPDATA%`. Code from an approved build could edit
   them, which is another reason for the separate Windows user.
9. **Computer name** appears in the public approval line. Remove it if you'd rather not publish it.

## What was tested, and what was not

Tested on Echo's Linux box (Debian, g++ 14, JUCE 8.0.4):
- The JUCE app and the unit tests compile.
- 151 of 151 unit tests pass, covering allowed and blocked commands, injection attempts, traversal, Windows-style
  paths, symlink escapes, redaction, and job validation.
- An end-to-end dry run against a local git "origin" passed: plan, run refused before approval, a "no" answer
  ignored, YES approves, the job runs, results are redacted and pushed to `relay/results-<id>`, a re-run is
  skipped, an edited-after-approval job is refused, the STOP file works, and a config that points the allowlist
  at the repo is refused.
- The timeout and output cap work: a hung `cargo run` was killed after 5 s, and 1.8 MB of output was capped.
- `setup.ps1` parses cleanly in PowerShell 7.4.

**Not tested on Windows:** the MSVC build, junction and reparse-point detection, `.exe`-only launching, Git
Credential Manager push, `npm-cli.js` launching, process-tree behavior on timeout, the Ctrl+C handler, and
`setup.ps1` actually running. The symlink unit tests are skipped (not passed) on Windows unless Developer Mode
or admin allows creating symlinks.

## Open questions for Loso, ChatGPT and Muse

1. Make the repo private before any results are published? (Recommended.)
2. Separate Windows user, Windows Sandbox, or just the current user to start?
3. Keep network jobs off for good, or allow them per batch?
4. Build the clean-environment and Job Object launcher (C++ Win32, or Rust glue) before first use?
5. JUCE licence: JUCE 8 is dual-licensed, **AGPLv3** or a **commercial JUCE licence** (including the free
   Starter tier, which has a revenue limit; check the current terms). A small internal tool is low-risk, but
   the same choice applies to Loso Studio itself. Loso's call.
6. Should `cmake` configure (which fetches dependencies) ever be allowed, or stay manual?
