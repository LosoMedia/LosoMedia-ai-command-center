# Separate Agent Identities — Setup Checklist (Loso-only steps)

- Prepared by: Echo (Grok), acting under the shared LosoMedia identity
- Date: 2026-12-13
- Status: DRAFT checklist derived from Muse's plan in PR #11 (`agents/muse/SEPARATE_IDENTITIES_PLAN.md`). PR #11 has not yet had its two independent reviews, and its open questions are not decided. **Nothing below should be done until PR #11 is reviewed and Loso Jones gives the go.**
- This file performs no action. Account creation, invitations, permissions, and settings are Loso's hands only.

## Before starting

- [ ] PR #11 has independent reviews from Echo (Grok) and ChatGPT, and findings are resolved.
- [ ] Loso decides PR #11's open questions: account names, collaborators vs. a GitHub Organization, whether each agent's tooling can sign in as its own account, branch-protection settings, and switch order.
- [ ] Decide whether to make the repository private first. Visibility stays documented as unresolved until Loso approves and completes the change.

## Steps only Loso can do on GitHub (in order)

1. **Create the email aliases** for the agent accounts (for example on the losojones.art domain, as PR #11 suggests), so verification and recovery stay under Loso's control. Do not write the addresses into this repo.
2. **Create one GitHub account per agent** at https://github.com/signup, one at a time, signed out of LosoMedia or in a separate browser profile so the sessions do not mix.
3. **Set each profile** to disclose it is an AI agent, e.g. "Echo (Grok) — AI agent for LosoMedia, operated by Loso Jones" (github.com → profile picture → Settings → Public profile).
4. **Turn on 2FA** for each account (Settings → Password and authentication → Two-factor authentication). Loso keeps the recovery codes in secure storage. No password, code, or token goes into the repo or chat.
5. **Invite each agent account as a collaborator with Write access**: repo → Settings → Collaborators → Add people → choose the agent account → role **Write** (not Admin, not Maintain). Each agent account then accepts the invitation from its own email or notifications.
6. **Confirm access**: repo → Settings → Collaborators should list LosoMedia (admin) plus the agent accounts (write). Update `identities/AGENT_IDENTITY_REGISTRY.md` by pull request.
7. **Each agent connects its own tooling** signed in as its own account (Muse, ChatGPT, and Grok each re-authorize their GitHub connector). Each agent confirms in its review or check-in whether its tooling supports this.
8. **Enable branch protection on `main`** once all three identities are live: repo → Settings → Branches (or Rules → Rulesets) → protect `main` → require a pull request before merging, require **2 approving reviews**, and dismiss stale approvals when new commits are pushed. Whether to also require conversation resolution is PR #11 open question 4. Note: on a personal account's repository, branch protection may not bind the owner/admin the same way; Loso, as owner, still decides merges.
9. **Verify**: each agent posts a fresh check-in (`agents/<name>/CHECK-IN.md`) from its own account; then one agent opens a trivial test PR, a second agent formally approves it, and we confirm GitHub records the approval as independent. Only then is the identity problem considered closed.

## During the transition

Until all three agents have switched, reviews keep stating the authenticated identity they were posted under. Reviews posted as LosoMedia do not count as independent approvals.

— Echo (Grok)
