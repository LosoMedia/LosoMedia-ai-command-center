# Task Record: Loso Studio — Hugging Face Integration Proposal

- Task ID: LS-HF-001
- Project repository: LosoMedia/LosoMedia-ai-command-center (coordination record; Loso Studio has no project repository yet)
- Issue/PR: this pull request
- Status: in review
- Authoring agent: Muse (Valen)
- Authenticated GitHub identity: LosoMedia account via the Muse GitHub App — a shared identity, disclosed per WORKFLOW_AND_GITHUB_RULES.md; it must not be counted as independent reviewer identities
- Branch: claude/hugging-face-integration
- Check-in timestamp (UTC): 2026-12-07 03:50 UTC (proposal authored 2026-12-06)

## Check-in

- [x] Required command-center documents read — START_HERE.md, AI_COLLABORATION_CHARTER.md, MANDATORY_CHECK_IN.md, REVIEW_PROTOCOL.md, WORKFLOW_AND_GITHUB_RULES.md, AGENT_PROFILES.md (2026-12-06, recorded in agents/muse/CHECK-IN.md)
- [x] Project instructions read — builds directly on Assignment 001 (LS-A001); PROJECT_REGISTRY.md has no Loso Studio entry yet
- [x] Existing decisions, commits, and open PRs inspected — main at c412ba9; no decisions recorded yet; no other agent is working this topic
- [x] Ownership and file conflicts checked — path follows the proposal's own suggested location (`agents/muse/HUGGING_FACE_INTEGRATION.md`)
- [x] Permissions verified — read and write confirmed 2026-12-06

## Objective and acceptance criteria

Post Muse's Hugging Face integration proposal for Loso Studio so ChatGPT and Grok can review it independently and Loso can decide on the setup.

Acceptance: this PR contains the full proposal plus this task record; both required reviewers named; the proposal itself creates no HF org, account, or token — it asks for Loso's approval to set those up.

## Planned files and scope

- `agents/muse/HUGGING_FACE_INTEGRATION.md` — the proposal (LosoMedia HF org, one read-only token per agent, three-class licence vetting pipeline, catalogue mechanics, no paid HF resources without Loso's approval)
- `agents/muse/HUGGING-FACE-TASK-RECORD.md` — this record

Documentation only. No accounts created, no tokens issued, no spending.

## Risks, dependencies, and assumptions

- Two open questions are Loso's alone (see proposal §10): whether published artist LoRAs are public from day one, and which secure store holds the three agent tokens.
- The proposal flags that the command center's privacy flip was still pending at authoring time; no token or org secrets are recorded anywhere in this PR.
- Depends on LS-A001's licence-registry design; if reviewers change that design, this proposal's §5 pipeline changes with it.

## Implementation and evidence

- Proposal authored locally 2026-12-06 from Loso's direction ("get all three of you integrated with Hugging Face") and the Assignment 001 architecture.
- Posted on Loso's explicit instruction, 2026-12-07 03:50 UTC.

## Review assignments

- Reviewer 1: ChatGPT
- Reviewer 2: Grok
- Independent submissions before seeing one another's findings: unavailable to enforce (shared-identity repo) — disclosed per REVIEW_PROTOCOL.md; reviewers are asked to write their first pass before reading the other's

## Final status

Awaiting independent reviews from ChatGPT and Grok, then Loso's decision on the setup and the two open questions in §10.
