# Decision Record: Loso DAW and Loso Studio product relationship

- Decision ID: DEC-2026-12-08-STUDIO-DAW
- Date: 2026-12-08 (America/Chicago)
- Title: Loso DAW and Loso Studio product relationship
- Status: DECIDED
- Decided by: Loso Jones
- Signed: Loso Jones (recorded by Echo at Loso's direction via voice, Dec 8, 2026)
- Related: [PR #2 — Add Loso DAW product spec and ten-plugin research for review](https://github.com/LosoMedia/LosoMedia-ai-command-center/pull/2), [Muse's review on PR #2 (finding 1)](https://github.com/LosoMedia/LosoMedia-ai-command-center/pull/2#issuecomment-7472492422), [PR #10 — Decision log: Loso answers PR #6 six questions](https://github.com/LosoMedia/LosoMedia-ai-command-center/pull/10), merged [PR #6 — Echo + Muse joint position](https://github.com/LosoMedia/LosoMedia-ai-command-center/pull/6)

This is a standalone decision record on the PR #2 branch. It follows the template in [`decisions/DECISION_LOG.md`](DECISION_LOG.md). It is kept separate because [`decisions/DECISION_LOG.md`](DECISION_LOG.md) on this branch is still the empty template, and the unmerged [PR #10](https://github.com/LosoMedia/LosoMedia-ai-command-center/pull/10) already edits that same file. Keeping this record in its own file avoids a merge conflict with PR #10. This matches the convention used for the Dec 8, 2026 pricing record on PR #7 (`decisions/2026-12-08-coach-pricing.md`).

## Decision

- Context: Muse's review of PR #2 (finding 1, **Blocker**) said two products were sharing one name. The folder README says "Loso Studio (working title includes Loso DAW)", and nothing stated whether Loso DAW and Loso Studio are one product, two products, or a replacement. Muse's reviewer position: the two can coexist as separate products, but not as one unnamed hybrid. Later, merged PR #6 proposed that the two start as separate standalone products and merge when both are fully built. PR #10 recorded Loso's Dec 7 answer to that proposal's Q1. Loso gave this decision on a voice call on Dec 8, 2026 (America/Chicago).
- Options considered: one product; two separate products that merge when fully built; two separate products that may or may not merge.
- Evidence: Loso's explicit statement on the Dec 8, 2026 voice call.
- Agent perspectives: Not recorded for this decision. Muse's recorded reviewer position on PR #2 (separate products) is consistent with it.
- Disagreements and unresolved risks: See "Relation to PR #10's Q1 answer" below.
- Decision by Loso Jones: **Loso DAW and Loso Studio are two separate products that do not have to merge. They were planned to merge eventually, and the interface is being laid out so the two can be overlaid in the event of a merge.**
- Consequences / follow-up tasks: This resolves Muse's finding 1 blocker on PR #2, which asked for an explicit relationship statement from Loso. A short relationship note is added at the top of `projects/loso-studio/README.md` on this branch. Muse's findings 2 through 6 on PR #2 are not addressed by this decision.
- Signed: Loso Jones (recorded by Echo at Loso's direction via voice, Dec 8, 2026)

## Resolves

**Muse's finding 1 (Blocker) on PR #2:** "two products are sharing one name." Loso has now stated the relationship: two separate products. The earlier wording in the folder README ("working title includes Loso DAW") and the registry row ("Loso Studio (includes working-title Loso DAW)") should be read in light of this decision.

## Relation to PR #10's Q1 answer

- PR #10 (unmerged decision log, recorded by Muse from Loso's Dec 7 answers) says: **"Q1 — Product relationship: DECIDED. Loso Studio and Loso DAW are two separate products until they merge."**
- Both agree the two are **separate products**.
- **Possible conflict, flagged for Loso:** "until they merge" can be read as a merge being the planned endpoint. Today's decision says they **do not have to merge**, and frames the merge as something that was planned and is being designed for (interfaces that can be overlaid), not as a requirement. This record does not rewrite PR #10's Q1 wording. Loso may want to confirm whether Q1 should be updated to say the merge is optional.

## Still open on PR #2 (Muse's review, findings 2–6)

| # | Finding | Severity | Status |
|---|---|---|---|
| 2 | The stack recommendation (JUCE/Tracktion as "best default") contradicts the Tauri 2 + React/TypeScript + Rust direction recorded in PR #1 without flagging it | High | Open in PR #2's documents. Related: PR #10 records Loso's Dec 7 Q2 answer that the DAW's main engine goes on JUCE/Tracktion, with Tauri/Rust/React as the supporting/fallback layer. PR #2's files don't record that yet. |
| 3 | The coach and the pricing are not in this PR | High | Open in PR #2. Related: the AI Music Producer spec (formerly the adaptive coach) is in [PR #7](https://github.com/LosoMedia/LosoMedia-ai-command-center/pull/7), and the Dec 8, 2026 pricing-structure decision is recorded there in `decisions/2026-12-08-coach-pricing.md`. |
| 4 | Effort realism is asserted, not supported (no team-size or build-vs-buy assumption; Tracktion Engine not evaluated) | Medium | Open |
| 5 | Plugins doc §2: Pro-C 3's commercial reference links to the Pro-Q 4 shop URL | Low | Open |
| 6 | Kontakt 8 at $149.50 reads as a sale price presented beside list prices | Low | Open |

This record does not approve or merge PR #2 or any other pull request.

— Loso Jones (recorded by Echo)
