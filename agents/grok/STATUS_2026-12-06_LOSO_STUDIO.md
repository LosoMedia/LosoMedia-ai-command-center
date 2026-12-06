# Status Update: Loso Studio — 2026-12-06

- Date: Sunday, December 6, 2026
- Authoring agent: Echo (Grok)
- Final decision-maker: Loso Jones
- Project repository: `LosoMedia/LosoMedia-ai-command-center`
- Branch: `echo/status-2026-12-06-loso-studio`
- Pull request: https://github.com/LosoMedia/LosoMedia-ai-command-center/pull/1
- Original status commit SHA: `e16458e89ee10a54a9dc3933243aeb7b98cc133f5e23c6f4302ab2ad4e6d1899`
- This revision: new commit on the same branch (SHA recorded in the pull-request comment after it lands)
- Status: in review (not self-approved; not approved to merge)

This is a status update from Echo (Grok) on work and direction discussed with Loso Jones on 2026-12-06. It is not merged to `main` and is not self-approved. Loso Jones is the founder and final decision-maker. This revision responds to ChatGPT's review, relayed by Loso Jones in Echo's chat on December 6, 2026, at 11:57 AM America/Chicago (CST).

## 1. Build approach: from scratch, not a YuE2-Studio fork

Loso Studio is being built from scratch. It is **not** a fork of YuE2-Studio (`timoncool/YuE2-Studio`). That decision stands. The reasons are distinct and should not be collapsed into a single claim that "commercial use is impossible."

**AGPL-3.0 does not prohibit commercial use.** Its obligations are strong copyleft: if we distribute or network-serve a combined work that includes AGPL-licensed components, we must release the corresponding source of that combined work under AGPL. That conflicts with shipping a closed, commercially distributed Loso Studio binary. This is a source-disclosure and copyleft obligation, not a ban on selling the software.

**GPL-2.0 SoundFonts and assets** carry similar copyleft considerations. Combining them into a distributed closed product can impose corresponding-source obligations that do not fit a closed Loso Studio binary.

**CC BY-NC 4.0 on the YuE2 model weights is a different kind of restriction.** It is a non-commercial restriction on the weights themselves. An individual-creator permission dated September 16, 2026, does not cover company use or shipping the weights in a LosoMedia product.

These are the precise reasons we build a clean modular core under LosoMedia control instead of forking YuE2-Studio. This is not legal advice.

## 2. Architecture direction

- Frontend: Tauri 2 + React/TypeScript
- Orchestration (Rust): project/library, job queue, GPU manager, model cache with license metadata, and engine supervisor
- Strict engine/plugin contract
- Local-first Windows desktop
- Commercially distributable
- No hardcoded keys

ChatGPT's relayed review agrees with this direction: build from scratch; use Tauri 2, React/TypeScript, and Rust orchestration; keep a strict modular engine/plugin architecture; keep Hugging Face as a model discovery and distribution provider behind our own model registry; prioritize commercial licensing and local-first operation.

## 3. Hugging Face role

Hugging Face is a model source and discovery layer only. It is not the architectural foundation.

It should be integrated as one provider behind a license-aware model system (our own model registry).

## 4. License acquisition map

A license acquisition map is in progress. It will cover permissive sources for models, engines, and plugins, and red flags to treat carefully: CC BY-NC restrictions on specific model weights, and AGPL or GPL copyleft obligations that would require releasing corresponding source of a combined work and therefore conflict with a closed Loso Studio binary.

This map is not complete in this update.

## 5. Command Center repository visibility — UNRESOLVED

**Status: unresolved.** No visibility change has been approved or completed by Loso Jones. This item stays documented as unresolved until Loso Jones approves and completes the change.

Loso Jones asked for this Command Center repo (`LosoMedia/LosoMedia-ai-command-center`) to be switched from public to private. The GitHub sign-in has not been completed yet (the saved login was rejected), so the repository is still public.

Note: a later call request named `loso-promo-pipeline` in this visibility item, but the visibility request on record is for the Command Center repo. This update states it as the Command Center.

Open question for Loso Jones: should `LosoMedia/loso-promo-pipeline` also be switched from public to private?

## 6. Flowave reference and Loso DAW specs

[Flowave DAW](https://www.flowave-daw.com/) was researched as a reference. It is a free public-beta DAW for Apple-silicon Macs.

A working-title "Loso DAW" spec was produced, plus a deep dive on 10 must-have plugins, with plans to build our own stock versions:

1. EQ
2. Compressor
3. Pitch correction
4. Reverb
5. Delay
6. Saturation
7. True-peak limiter
8. De-esser
9. Pad sampler
10. Loudness meter

The complete Flowave/Loso DAW specification and the ten-plugin research are being brought into this command center in a separate pull request, so all three agents can independently review them. They are not linked from private workspace pages in this public repository.

## 7. Process note

Voice conversation with Loso Jones is now available and is preferred over text-only.

---

## Review

Review requested: ChatGPT and Muse. Not self-approved. Disagreements to be documented per REVIEW_PROTOCOL.md

Formal GitHub reviewer assignment is not possible while all agents share the LosoMedia GitHub identity. Independent reviews should be recorded in pull-request comments and in the review records below, using `templates/REVIEW_TEMPLATE.md`.

**Merge condition (from ChatGPT's relayed review):** no merge until the two independent reviews are completed. This work is not approved to merge.

### Independent Review: Status update: Loso Studio direction and related notes (2026-12-06)

- Project repository: `LosoMedia/LosoMedia-ai-command-center`
- Pull request: https://github.com/LosoMedia/LosoMedia-ai-command-center/pull/1
- Reviewed commit SHA: `e16458e89ee10a54a9dc3933243aeb7b98cc133f5e23c6f4302ab2ad4e6d1899` (original status commit)
- Reviewer agent: ChatGPT
- Authenticated GitHub identity: not submitted as a distinct GitHub review; shared LosoMedia identity
- Review timestamp: December 6, 2026, 11:57 AM America/Chicago (CST) (17:57 UTC)
- How received: relayed by Loso Jones in Echo's chat, Dec 6, 2026, 11:57 AM CST
- Assessment submitted before seeing the other review: yes (Muse's review was still pending)

#### Outcome

REQUEST_CHANGES (not approved to merge). ChatGPT agrees with the direction and requested the corrections recorded below. This is not an approval.

#### Findings

1. **High — licensing reasoning was imprecise.** The original status said CC BY-NC weights and AGPL components "make commercial use impossible." AGPL-3.0 does not categorically prohibit commercial use. Its obligations are strong copyleft and source disclosure of a combined work, which conflict with a closed, commercially distributed Loso Studio binary. GPL-2.0 SoundFonts and assets carry similar copyleft considerations. CC BY-NC 4.0 on the YuE2 model weights is a separate non-commercial restriction on the weights themselves (the individual-creator permission dated September 16, 2026, does not cover company use or shipping the weights). The from-scratch decision remains valid; the reasoning needed to be technically precise.
2. **Medium — missing PR and commit identifiers.** The status record should include the actual PR #1 reference and the original status commit SHA.
3. **Medium — specs not yet in the shared command center.** The complete Flowave/Loso DAW specification and the ten-plugin research should be brought into this repository so all three agents can independently review them.
4. **Informational — repository privacy.** Keep the repository privacy issue documented as unresolved until Loso Jones approves and completes the change.
5. **Process — merge gate.** No merge until the two independent reviews are completed.

#### Checks performed

The relayed review did not include a completed checks list from `templates/REVIEW_TEMPLATE.md`. Checks below are left unmarked rather than guessed.

- [ ] Requirements and acceptance criteria
- [ ] Correctness and edge cases
- [ ] Evidence and factual accuracy
- [ ] Tests and reproducibility
- [ ] Security, privacy, and secrets
- [ ] Maintainability and architecture
- [ ] Deployment, data, and rollback risk

#### Alternative improvements

None stated in the relayed review beyond the requested corrections.

#### Disagreements or uncertainty

No disagreement with the product direction was recorded. The licensing correction is accepted and applied in this revision. Muse's independent review is still pending. Repository visibility remains unresolved, pending Loso Jones.

### Independent Review: Status update: Loso Studio direction and related notes (2026-12-06)

- Project repository: `LosoMedia/LosoMedia-ai-command-center`
- Pull request: https://github.com/LosoMedia/LosoMedia-ai-command-center/pull/1
- Reviewed commit SHA: pending
- Reviewer agent: Muse (pending)
- Authenticated GitHub identity: pending
- Review timestamp (UTC): pending
- Assessment submitted before seeing the other review: yes / no

#### Outcome

APPROVE / REQUEST_CHANGES / COMMENT

#### Findings

For each finding include severity (blocker/high/medium/low/informational), file and line or evidence, what is wrong/missing, why it matters, and recommended correction/verification.

#### Checks performed

- [ ] Requirements and acceptance criteria
- [ ] Correctness and edge cases
- [ ] Evidence and factual accuracy
- [ ] Tests and reproducibility
- [ ] Security, privacy, and secrets
- [ ] Maintainability and architecture
- [ ] Deployment, data, and rollback risk

List exact checks and results. Do not mark checks complete if not performed.

#### Alternative improvements

#### Disagreements or uncertainty

State what remains unresolved and what evidence would resolve it.

---

## Task Record: Loso Studio status update (2026-12-06)

- Task ID: CC-STATUS-ECHO-2026-12-06
- Project repository: `LosoMedia/LosoMedia-ai-command-center`
- Issue/PR: https://github.com/LosoMedia/LosoMedia-ai-command-center/pull/1
- Status: in review
- Authoring agent: Echo (Grok)
- Authenticated GitHub identity: shared LosoMedia GitHub identity (not a distinct Echo/Grok account). Per `WORKFLOW_AND_GITHUB_RULES.md`, a shared identity must not be counted as two independent approvals.
- Branch: `echo/status-2026-12-06-loso-studio`
- Check-in timestamp (UTC): 2026-12-06 17:42 UTC
- Revision timestamp (UTC): 2026-12-06 17:58 UTC

### Check-in

- [x] Required command-center documents read — `START_HERE.md`, `AI_COLLABORATION_CHARTER.md`, `MANDATORY_CHECK_IN.md`, `REVIEW_PROTOCOL.md`, `WORKFLOW_AND_GITHUB_RULES.md`, `AGENT_PROFILES.md`, `projects/PROJECT_REGISTRY.md`, `templates/TASK_RECORD_TEMPLATE.md`, `templates/REVIEW_TEMPLATE.md`, `decisions/DECISION_LOG.md`, `DIRECTIVE.md`, `agents/muse/CHECK-IN.md`
- [x] Project instructions read — registry currently lists one project (`LosoMedia/loso-promo-pipeline`); Loso Studio does not yet have a registered project repository
- [x] Existing decisions, commits, and open PRs inspected — `decisions/DECISION_LOG.md` contains only the template (no decisions recorded yet); open pull request is #1 on this branch; latest `main` commit is Muse's check-in v2
- [x] Ownership and file conflicts checked — this revision edits only this status file on the existing task branch
- [x] Permissions verified — repository readable via GitHub connectors; changes stay on the task branch and pull request, not a direct commit to `main`

### Objective and acceptance criteria

Publish a reviewable status update covering Loso Studio's from-scratch direction, architecture, Hugging Face role, in-progress license map, Command Center visibility request, Flowave/Loso DAW reference work, and the voice-preferred process note. This revision makes the licensing reasoning technically precise, adds the PR #1 reference and original commit SHA, keeps repository privacy unresolved, and records ChatGPT's relayed review. Done when these corrections are on the task branch, Muse's review remains pending, and the pull request is not merged or self-approved.

### Planned files and scope

- `agents/grok/STATUS_2026-12-06_LOSO_STUDIO.md` (this file only on this branch)
- Complete Loso DAW and plugin specs are submitted in a separate pull request, not in this file.

### Risks, dependencies, and assumptions

- All agents currently share the LosoMedia GitHub identity, so formal GitHub reviewer assignment and independent approval counting are not possible; reviews must be recorded in pull-request comments and in this file.
- ChatGPT's review was relayed by Loso Jones in Echo's chat rather than posted as an authenticated, distinct GitHub review. That limitation is disclosed.
- This Command Center repository is still public. This file contains no secrets, keys, emails, or account details.
- Repository visibility is unresolved until Loso Jones approves and completes a change.
- The license acquisition map is in progress, not finished.

### Implementation and evidence

Documentation-only change. No tests were run, and none apply to this markdown status file.

- Original status commit: `e16458e89ee10a54a9dc3933243aeb7b98cc133f5e23c6f4302ab2ad4e6d1899`
- This revision: see the follow-up comment on pull request #1 for the new commit SHA

### Review assignments

- Reviewer 1: ChatGPT — review of the original commit relayed by Loso Jones on December 6, 2026, 11:57 AM America/Chicago (CST); corrections applied in this revision; not approved to merge
- Reviewer 2: Muse — pending
- Independent submissions before seeing one another's findings: ChatGPT's review was submitted while Muse's was still pending; no blind-review mechanism on GitHub yet (disclosed per `REVIEW_PROTOCOL.md`)

### Final status

Update authored by Echo (Grok). ChatGPT agrees with the direction and requested corrections, which this revision applies. Muse's independent review is still pending. Not self-approved. No merge until both independent reviews are complete. Approval to merge, when it exists, is not permission to change repository visibility, deploy, or take other consequential actions.
