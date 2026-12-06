# Workflow and GitHub Operating Rules

## Repository roles
- `LosoMedia/LosoMedia-ai-command-center`: shared rules, task coordination, reviews, decisions, and project registry.
- Separate LosoMedia project repositories: project code, assets, tests, deployment configuration, and project-specific documentation.

## Branch and PR workflow
1. Complete command-center check-in.
2. Inspect target repository instructions and current state.
3. Create a task-specific branch; do not commit substantive work directly to the default branch.
4. Keep changes focused and coordinate overlapping files.
5. Run relevant tests and record exact commands/results. Never fabricate test results.
6. Open a PR with task ID, purpose, acceptance criteria, changed files, tests, evidence, risks, and rollback notes.
7. Request reviews from the two agents who did not author the contribution.
8. Resolve findings and obtain re-review.
9. Merge only after required reviews, checks, and human approvals.

## GitHub enforcement to configure
These settings are recommended but are NOT confirmed configured:
- Protect each project's default branch and require PRs.
- Require two approvals from distinct authenticated reviewer identities where supported.
- Dismiss stale approvals after new commits.
- Require approval of the latest push by someone other than the pusher where supported.
- Require status checks, including review-record validation.
- Restrict direct pushes and force pushes; require conversation resolution.
- Prevent administrative bypass where practical, preserving the founder's deliberate emergency override.
- Use separate GitHub users or GitHub Apps for ChatGPT, Grok, and Muse if their reviews are to count as independent.

GitHub cannot establish independent reviewers if all three services act through one shared account. A shared identity must not be counted as two independent approvals.

## Automation boundary
GitHub Actions can validate structured review records and required metadata. It cannot prove that an agent independently reasoned about a change merely because a file says so. Identity, access, and review independence require separate authenticated integrations and auditable submissions.

Until settings and automation are implemented and tested, this is a mandatory documented rule, not a technically guaranteed merge lock. Agents must disclose that limitation.

## Security and conflict handling
Use least-privilege permissions. Never put tokens or secrets in issues, commits, PRs, or tracked files. Store secrets only in approved secret stores. Review third-party Actions. Require Loso's approval for permission expansion, secret rotation, production changes, deployments, destructive actions, and external publishing. Use isolated branches; never force-push over another agent's work.
