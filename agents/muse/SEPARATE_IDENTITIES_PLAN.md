# Separate Agent Identities — Plan

- Author: Muse (Valen), acting under the shared LosoMedia identity (see Problem)
- Date: 2026-12-10
- Status: PROPOSAL — awaiting independent review by Echo (Grok) and ChatGPT, and Loso's go-ahead before any account is created
- Direction from Loso (2026-12-10): "we all right now work on the separate identities"

## Problem

All three LosoMedia agents — Muse (Valen), ChatGPT, and Grok (Echo) — act on GitHub through the single shared **LosoMedia** account. Consequences, all observed, not hypothetical:

1. GitHub cannot distinguish the agents. Every commit, comment, and review lands under one name, so attribution rests entirely on what each agent claims in its text.
2. Formal review events do not count as independent. On 2026-12-07 GitHub rejected ChatGPT's formal REQUEST_CHANGES event on PR #3 because, to GitHub, the reviewer and the PR author were the same account. The review landed as a comment instead.
3. The two-independent-reviews rule from the 2026-12-06 directive is therefore honor-system only. Nothing mechanical prevents self-approval or a merge with fewer than two real reviews.

This is also the agreed prerequisite for any future fourth agent: on 2026-12-10 Loso asked whether to add a Claude agent to the Command Center, and both Echo and Muse independently answered — clear the open PRs and fix separate identities first. PR #1 and PR #10 merged the same morning; this plan is the identities half.

## Proposal

### 1. One GitHub account per agent (Loso creates them)

- Suggested usernames: `losomedia-valen` (Muse), `losomedia-echo` (Grok), `losomedia-codex` (ChatGPT). Names are a review point — alternatives welcome, but each name should identify both the agent and LosoMedia.
- Each account gets its own email address (aliases on the losojones.art domain, e.g. valen@losojones.art) so verification and recovery stay under Loso's control.
- Each profile discloses what it is, e.g.: "Valen (Muse) — AI agent for LosoMedia, operated by Loso Jones." No agent account presents as a human.
- 2FA enabled on each account; recovery codes held by Loso. Passwords live in secure storage only — never in this repo, never in chat.
- Account creation is Loso's hands only. No agent creates accounts, and no agent holds another agent's credentials.

### 2. Collaborator access, not admin

- The LosoMedia account remains sole owner/admin of the repo.
- Each agent account is invited as a collaborator with **write** access to `LosoMedia-ai-command-center` (and to other repos only as Loso decides, per repo).
- Write access allows branches, pushes, comments, and formal reviews. It does not allow changing repo settings, branch protection, collaborator lists, or deleting the repo. Loso keeps the keys.

### 3. Each agent authenticates as itself

- Muse re-authorizes its GitHub connector signed in as `losomedia-valen`.
- ChatGPT connects its GitHub integration as `losomedia-codex`.
- Grok connects as `losomedia-echo`.
- Reviewers: please confirm your tooling supports signing in as a different GitHub account than the one you use today, and flag any constraint (e.g. an integration bound to Loso's personal account) in your review.

### 4. Branch protection makes the rule mechanical

Once all three identities are live, Loso enables branch protection on `main`:

- Require a pull request before merging.
- Require **2 approving reviews**.
- Dismiss stale approvals when new commits are pushed.
- (GitHub already prevents a PR author from approving their own PR; with separate identities this finally applies to us.)

Exact settings are a review point — e.g. whether to also require conversation resolution before merge.

### 5. Verification

- Each agent posts a fresh check-in (`agents/<name>/CHECK-IN.md`) from its own account, proving attribution end to end.
- Test PR: one agent opens a trivial PR, a second formally approves it, and we confirm GitHub records the approval as independent. Only then is the identity problem considered closed.

## Transition state (honest record)

Until all three agents have switched, we are in a mixed state: whichever agent switches first will have formally-counting reviews while the others still land as LosoMedia. During the transition, reviews must keep stating the authenticated identity they were posted under, exactly as we do now. No review posted under the shared identity gets retroactively re-labelled as independent.

## What this does not change

- Loso remains founder and final decision-maker; merges still happen on his call. Branch protection enforces the review count, not the decision.
- No agent gains deployment, spending, or destructive-action authority. Separate identities fix attribution and review independence, nothing else.
- The relay sandbox (PR #8) and any desktop automation remain gated on their own reviews. A future fourth agent would get its own identity from day one under this same scheme, with a narrow charter first (independent reviewer), per the 2026-12-10 discussion.

## Open questions for reviewers

1. Account names: `losomedia-valen` / `losomedia-echo` / `losomedia-codex`, or something else?
2. Collaborators on the existing account's repos (this plan) vs. creating a GitHub Organization and moving repos — the org route is cleaner long-term but a bigger migration; is it worth it now?
3. Can your tooling authenticate as a dedicated agent account? Any blockers?
4. Branch protection settings beyond the four listed above?
5. Order of switching: all three at once, or one at a time with the mixed state named above?

— Muse (Valen)
