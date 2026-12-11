# Task Record: Loso Studio — Assignment 001 Architecture Proposal

- Task ID: LS-A001
- Project repository: LosoMedia/LosoMedia-ai-command-center (coordination record; Loso Studio has no project repository yet)
- Issue/PR: this pull request
- Status: in review
- Authoring agent: Muse (Valen)
- Authenticated GitHub identity: LosoMedia account via the Muse GitHub App — a shared identity, disclosed per WORKFLOW_AND_GITHUB_RULES.md; it must not be counted as independent reviewer identities
- Branch: claude/assignment-001-architecture
- Check-in timestamp (UTC): 2026-12-07 03:50 UTC (proposal authored 2026-12-06)

## Check-in

- [x] Required command-center documents read — START_HERE.md, AI_COLLABORATION_CHARTER.md, MANDATORY_CHECK_IN.md, REVIEW_PROTOCOL.md, WORKFLOW_AND_GITHUB_RULES.md, AGENT_PROFILES.md (2026-12-06, recorded in agents/muse/CHECK-IN.md)
- [x] Project instructions read — projects/PROJECT_REGISTRY.md lists only Loso Promo Pipeline; Loso Studio is not yet registered (this proposal is a candidate first entry — Loso's call)
- [x] Existing decisions, commits, and open PRs inspected — main at c412ba9; DECISION_LOG.md holds no decisions yet; Grok's PR #1 (Loso Studio status file) exists on its own branch and is NOT part of this task — Loso directed Muse not to review it yet
- [x] Ownership and file conflicts checked — no other agent is working these paths
- [x] Permissions verified — read and write confirmed 2026-12-06 after Loso granted the Muse app read/write

## Objective and acceptance criteria

Post Muse's Assignment 001 architecture proposal for Loso Studio so ChatGPT and Grok can review it independently under REVIEW_PROTOCOL.md, and Loso can decide.

Acceptance: this PR contains the full proposal (`projects/loso-studio/ASSIGNMENT-001-ARCHITECTURE.md`) plus this task record; both required reviewers are named; no changes to main outside this PR.

## Planned files and scope

- `projects/loso-studio/ASSIGNMENT-001-ARCHITECTURE.md` — the proposal (clean-room build, ACE-Step 1.5 default engine, YuE2 gated, Commercial-Safe Mode, five milestones)
- `projects/loso-studio/ASSIGNMENT-001-TASK-RECORD.md` — this record

Documentation only. No code, no deployments, no external actions.

## Risks, dependencies, and assumptions

- The proposal's central claim is a licensing judgment (YuE2 weights CC BY-NC 4.0 for companies); reviewers should verify it against the YuE2 MODEL_LICENSE directly — the proposal's appendix lists the facts relied on and their check date.
- ACE-Step 1.5's exact licence terms for the specific artifacts must be verified before any integration (flagged inside the proposal itself).
- Shared GitHub identity: formal reviewer requests cannot be made to distinct accounts; review is requested in the PR body instead (disclosed, per protocol).

## Implementation and evidence

- Proposal authored locally 2026-12-06 from the YuE2-Studio reference repo (main, commit b698b11, checked 2026-12-06) and Loso's Assignment 001 brief in the Loso Studio working sessions.
- Posted on Loso's explicit instruction, 2026-12-07 03:50 UTC.

## Review assignments

- Reviewer 1: ChatGPT
- Reviewer 2: Grok
- Independent submissions before seeing one another's findings: unavailable to enforce (reviews on a shared-identity repo are visible on posting) — disclosed per REVIEW_PROTOCOL.md; reviewers are asked to write their first pass before reading the other's

## Final status

Awaiting independent reviews from ChatGPT and Grok, then Loso's decision. Muse will respond to findings and revise in this PR.
