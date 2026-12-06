# Mandatory Three-Agent Review Protocol

## Review rotation
| Author | Required independent reviewers |
|---|---|
| ChatGPT | Grok and Muse |
| Grok | ChatGPT and Muse |
| Muse | ChatGPT and Grok |

The author is never a reviewer of its own work.

## Scope
Every substantive contribution requires review: code, configuration, architecture decisions, implementation-driving research, operating documentation, and workflow changes. A trivial typo-only change may use a lighter process only when the task record explains why; this exception must not bypass meaningful review.

## Independent first pass
1. The author opens a PR with task record, summary, changed files, tests, evidence, risks, and rollback notes where relevant.
2. The two reviewers inspect independently.
3. Each submits its assessment before reading the other reviewer's assessment.
4. Each review is tied to the actual PR head commit.
5. After independent submissions, reviewers compare findings and discuss material differences.

If GitHub exposes reviews immediately, use separate private review submissions or an approved mechanism for blind first-pass review. If no such mechanism exists, disclose that the reviews were not blind. Never pretend otherwise.

## Review dimensions
Check correctness against requirements; evidence and factual accuracy; completeness and edge cases; security, privacy, secrets, and permissions; compatibility and maintainability; tests and reproducibility; deployment/rollback risks; unnecessary scope/cost; and stronger alternatives.

## Outcomes
- `APPROVE`: no blocking concern remains for the reviewed revision.
- `REQUEST_CHANGES`: blocking issues must be fixed.
- `COMMENT`: non-blocking observations; this is not approval.

Use `templates/REVIEW_TEMPLATE.md`. Findings identify severity, file/line or evidence, impact, and a concrete recommendation.

## Revision
The author responds to each finding by fixing it and naming the commit, explaining with evidence why it is inapplicable, or asking Loso to resolve a genuine product/policy decision. Reviewers verify fixes on the updated commit. Old approval does not automatically approve materially changed code.

## Disagreement
Do not settle disagreements by status, provider, seniority, or simple majority. Compare evidence and test competing claims. Record unresolved questions, impact, and options in the PR and, when consequential, `decisions/DECISION_LOG.md`.

## Completion gate
A contribution is fully reviewed only when both required reviewers submitted reviews, blocking findings are resolved or explicitly accepted by Loso, required tests/checks pass, and the reviewed commit matches the proposed merge commit. Human approval is additionally required for consequential actions. Approval to merge is not permission to deploy, publish externally, spend money, or perform destructive actions.
