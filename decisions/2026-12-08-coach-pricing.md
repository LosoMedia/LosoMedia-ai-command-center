# Decision Record: Adaptive coach / AI Music Producer pricing structure

- Decision ID: DEC-2026-12-08-PRICING
- Date: 2026-12-08 (America/Chicago)
- Title: Adaptive coach / AI Music Producer pricing structure
- Status: DECIDED — pricing structure only
- Decided by: Loso Jones
- Signed: Loso Jones (recorded by Echo at Loso's direction via voice, Dec 8, 2026)
- Related: [PR #7 — Define Loso AI Music Producer product experience](https://github.com/LosoMedia/LosoMedia-ai-command-center/pull/7), `projects/loso-studio/AI_MUSIC_PRODUCER_SPEC.md` (§5.5, §7, §14 item 6)

This is a standalone decision record on the PR #7 branch. It follows the template in [`decisions/DECISION_LOG.md`](DECISION_LOG.md). It is kept separate because [`decisions/DECISION_LOG.md`](DECISION_LOG.md) on this branch is still the empty template, and the unmerged [PR #10](https://github.com/LosoMedia/LosoMedia-ai-command-center/pull/10) already edits that same file. Keeping this record in its own file avoids a merge conflict with PR #10. It can be copied into `decisions/DECISION_LOG.md` later if Loso wants one combined log.

## Decision

- Context: The Loso DAW adaptive coach, now called the **Loso AI Music Producer** (PR #7), recorded recurring flat-rate access as Loso's direction, as opposed to charging per production guidance interaction or per prompt. The spec left the price, billing period, and tier structure open (§5.5, §7). §14 item 6 listed "Define the flat-rate amount, billing period, included features, and exclusions; confirm multi-project access and no time-metered production guidance" as open. Loso gave this decision on a voice call on Dec 8, 2026 (America/Chicago).
- Options considered: flat-rate subscription; usage- or credit-based / per-prompt charging.
- Evidence: Loso's explicit statement on the Dec 8, 2026 voice call.
- Agent perspectives: Not recorded for this decision.
- Disagreements and unresolved risks: None recorded. Dollar amounts and discount terms are still open (see below).
- Decision by Loso Jones: **Pricing for the Loso DAW adaptive coach (now the "Loso AI Music Producer") is a flat monthly fee as the base rate, with optional prepaid tiers at quarterly (3-month), half-year (6-month), and full-year (12-month) intervals. It is not credit-based and not per-prompt.**
- Scope of this decision: It settles the **structure**: monthly flat base rate plus optional prepaid 3-, 6-, and 12-month tiers. It does **not** set the dollar amount for any tier or any prepay discount. The PR #7 spec does not specify those either.
- Consequences / follow-up tasks: Update the PR #7 spec's pricing sections to match (done on this branch). Set the tier amounts and any prepay discount later, as a separate decision by Loso.
- Signed: Loso Jones (recorded by Echo at Loso's direction via voice, Dec 8, 2026)

## Supersedes

This explicit structure supersedes earlier flat-rate discussion of this item, including any prior ChatGPT and Muse review of the flat-rate model.

Note for accuracy: as of this record, no formal ChatGPT or Muse review of the pricing on PR #7 was found in the command center. PR #7's only non-bot comments are review requests and product-direction updates. This line records Loso's instruction and does not claim that such a review exists.

## Remaining open decisions from PR #7 (§14)

| # | Open decision (§14 of the AI Music Producer spec) | Status after this decision |
|---|---|---|
| 1 | Whether the twelve-stage map is visible as optional onboarding / reference material, or stays mainly an internal production guidance framework | Unresolved |
| 2 | The exact boundary between Loso DAW AI producer features and Loso Studio generation features | Unresolved |
| 3 | Which DAW engine and command interface will expose project state and actions | Unresolved in PR #7. Related: the unmerged [PR #10](https://github.com/LosoMedia/LosoMedia-ai-command-center/pull/10) records Loso's Dec 7 answer that the DAW's main engine is JUCE/Tracktion. The command interface for the AI producer is not specified there. |
| 4 | The first release's supported recording, editing, mixing, analysis, and export actions | Unresolved |
| 5 | Whether the two proposed reward tracks ship, and their point and redemption rules | Unresolved. Related: PR #10 records Loso's Dec 7 answer on reward tracks as "accepted in principle, pushed back — not a priority right now." |
| 6 | Define the flat-rate amount, billing period, included features, and exclusions; confirm multi-project access and no time-metered production guidance | **Partly resolved.** RESOLVED: the pricing structure, a flat monthly fee as the base rate plus optional prepaid quarterly (3-month), half-year (6-month), and full-year (12-month) tiers; not credit-based, not per-prompt. STILL UNRESOLVED: the dollar amount for each tier, any prepay discount, what each tier includes and excludes, and external / cloud compute costs. The "no time-metered production guidance" point matches the not-per-prompt structure recorded here. Multi-project access still needs Loso's explicit confirmation. |
| 7 | Which features may use remote services, and what explicit consent is required | Unresolved |
| 8 | What "complete" means for each standalone product before any future Studio/DAW merge | Unresolved in PR #7. Related: PR #10 records Loso's partial answer that "fully built" means when Loso and all three agents are satisfied, and that the combined product name is not yet decided. |

### Still-open pricing details (from §14 item 6 and §7)

- Dollar amount of the monthly base rate
- Dollar amounts of the quarterly, half-year, and full-year prepaid tiers
- Any prepay discount for the longer prepaid tiers
- Included features and exclusions for each tier
- Whether the flat rate covers the AI producer alone or a DAW bundle
- Which features run locally vs. create third-party or cloud costs, and how separately costly services are disclosed and billed
- Offline behavior, and funding for updates, support, and model compatibility

This record does not approve or merge PR #7 or any other pull request.

— Loso Jones (recorded by Echo)
