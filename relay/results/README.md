Results land on per-batch branches named `relay/results-<job-id>`, under `relay/results/<job-id>/`:
`stdout.txt` (combined command output, redacted, capped), `stderr.txt` (relay-agent errors),
`diff.patch` (sandbox `git status` + `git diff HEAD`, redacted, capped) and `summary.json`.
This repo is public: everything here is visible to anyone.
