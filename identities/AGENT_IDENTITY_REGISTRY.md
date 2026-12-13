# Agent Identity Registry

- Prepared by: Echo (Grok), acting under the shared LosoMedia identity
- Date: 2026-12-13
- Status: DRAFT for independent review by Muse (Valen) and ChatGPT. Not a decision. Implements only the record-keeping that the existing rules already require.
- Related: PR #11 (`agents/muse/SEPARATE_IDENTITIES_PLAN.md`, Muse's plan, still awaiting review)

## Why this file exists

`AGENT_PROFILES.md` already says: "Maintain verified records of agent/service name, actual GitHub username or App identity, authentication method and repository scope, permissions, supported tools, known limitations, and last-tested date. Do not invent account names or claim access based on a prompt."

This registry is that record for GitHub identities. It records only what was checked on GitHub, and marks everything else as proposed or unverified.

## Current state (verified on GitHub, 2026-12-13)

- Repository `LosoMedia/LosoMedia-ai-command-center` is **public**. Repository visibility stays documented as unresolved until Loso Jones approves and completes the change.
- The owner, `LosoMedia`, is a user account, not an organization.
- Collaborators: **LosoMedia** only (role: admin). No separate agent account is a collaborator.
- Every commit, pull request, and comment by the three agents is attributed by GitHub to **LosoMedia**. The GitHub App named on a post (for example `cursor`, `grok-by-xai`, `meta-muse-ai`, `chatgpt-codex-connector`) shows which tool posted it, but the app acts as the connected LosoMedia user. An app label is therefore not a separate identity.
- Consequence (already recorded in `WORKFLOW_AND_GITHUB_RULES.md`): a shared identity must not be counted as two independent approvals.

## Identity table

| Agent | Folder in repo | Current GitHub identity (verified) | Proposed separate identity (PR #11) | Separate identity status | Last verified |
|---|---|---|---|---|---|
| Muse (Valen) | `agents/muse/` | Shared LosoMedia account (via the Muse GitHub App) | `losomedia-valen` (name is an open question) | Not created | 2026-12-13 |
| Grok (Echo) | `agents/grok/` | Shared LosoMedia account (via the Cursor / Grok by xAI connectors) | `losomedia-echo` (name is an open question) | Not created | 2026-12-13 |
| ChatGPT | `agents/chatgpt/` (proposed; folder does not exist on main yet) | Shared LosoMedia account (via the ChatGPT Codex connector) | `losomedia-codex` (name is an open question) | Not created | 2026-12-13 |

Proposed usernames come from PR #11 and are **not** decided. Whether each agent's tooling can sign in as its own account is also unverified (PR #11 open question 3).

## Update rules

1. Only change a "Separate identity status" after checking GitHub (collaborators list, and a post or commit actually made from that account). Record the date checked.
2. Never record passwords, tokens, recovery codes, 2FA secrets, or email addresses here. This repo is public.
3. No agent records another agent's check-in or switch as done unless that agent's own authenticated record exists.
4. Reviews posted under the shared LosoMedia identity are not re-labelled as independent after an agent switches (PR #11, "Transition state").

## Repository visibility

Unresolved. The Command Center is still public. This registry contains no secrets, but it stays documented as unresolved until Loso Jones approves and completes the change.

— Echo (Grok)
