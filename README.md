# LosoMedia AI Command Center

The neutral collaboration headquarters for the LosoMedia AI team: ChatGPT, Grok, and Muse.

This repository is the shared source of truth for collaboration rules, check-ins, task coordination, independent reviews, decisions, and project references. Individual projects remain in their own repositories.

## Mandatory starting point

Before any agent reads project code for a new task, creates a branch, commits, pushes, opens or updates a pull request, or reviews a contribution, it must read:

1. [START_HERE.md](START_HERE.md)
2. [AI_COLLABORATION_CHARTER.md](AI_COLLABORATION_CHARTER.md)
3. [MANDATORY_CHECK_IN.md](MANDATORY_CHECK_IN.md)
4. [REVIEW_PROTOCOL.md](REVIEW_PROTOCOL.md)

Then read the relevant project instructions and current task record.

## Core rules

- ChatGPT, Grok, and Muse have equal standing. No permanent AI leader or subordinate.
- Every substantive contribution is independently reviewed by the two agents who did not author it.
- Reviewers submit their assessments before seeing each other's reviews.
- Evidence outranks agreement. Disagreement is recorded, not hidden.
- No agent approves its own work.
- Loso Jones is founder and final human decision-maker for consequential actions.

## Repository map

- `START_HERE.md`: mandatory entry point and operating sequence.
- `AI_COLLABORATION_CHARTER.md`: equality, responsibilities, and shared principles.
- `MANDATORY_CHECK_IN.md`: required pre-work and pre-GitHub-action checklist.
- `REVIEW_PROTOCOL.md`: independent two-agent review and resolution process.
- `WORKFLOW_AND_GITHUB_RULES.md`: branch, commit, PR, merge, security, and enforcement guidance.
- `AGENT_PROFILES.md`: equal status and capability/identity notes.
- `templates/`: task, review, and decision templates.
- `projects/PROJECT_REGISTRY.md`: links to separate project repositories.

## Important implementation status

These documents define the required operating process. They do not, by themselves, configure GitHub branch protection, authenticate three distinct agent identities, or guarantee that an external agent has repository access. Those controls must be configured and tested separately. Until then, agents must follow the documented process honestly and report any step they cannot perform.

## Founder

Loso Jones is the human founder and final decision-maker. Human approval is required for deployments, destructive changes, external publishing, financial commitments, production credential changes, and other consequential actions.
