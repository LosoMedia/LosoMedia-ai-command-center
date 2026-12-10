# Decision Log


Record consequential operating and project decisions here.


## Decision template


### [YYYY-MM-DD] — [Decision title]


- Context:

- Options considered:

- Evidence:

- Agent perspectives:

- Disagreements and unresolved risks:

- Decision by Loso Jones:

- Consequences / follow-up tasks:

- Related issue, PR, or project:


Do not mark a proposal as approved until Loso has actually made the decision. Distinguish proposals from decisions.


### 2026-12-07 — Loso's answers to PR #6's six open questions (Loso Studio & Loso DAW)

- Context: PR #6 (Echo + Muse joint position on Loso Studio and Loso DAW) posed six open questions for Loso Jones. Loso answered them in chat with Muse (Valen) on 2026-12-07 (America/Chicago); Muse recorded them here at Loso's direction ("put them into the command center for me and push it").
- Guiding principle (Loso, 2026-12-07): what we are building has to be significantly different from anything else out there — that is the whole point of the use case; nobody else is doing it.
- Q1 — Product relationship: DECIDED. Loso Studio and Loso DAW are two separate products until they merge.
- Q2 — Stack: DECIDED. The DAW's main engine goes on JUCE/Tracktion, the traditional DAW framework. Tauri/Rust/React is kept as the supporting/fallback layer for everything else. (This changes PR #6's proposed shared Tauri shell as the DAW's main stack; the shell proposal stands for Loso Studio and the shared/supporting parts.)
- Q3 — "Fully built" and the combined name: PARTIAL. "Fully built" means when Loso and all three agents are satisfied (Loso's words: "whenever we're all fucking satisfied"). The combined product's name is NOT yet decided.
- Q4 — Amend the DAW spec's no-generative-music line for a licensed voice layer on the piano roll: DEFERRED by Loso. He wants to understand first what the voice-layer licensing actually requires; revisit after that is clear. (For the revisit: the licensing question is about the singing-voice model's weights — commercial-use rights — plus the consent of any real artist whose voice a model is based on.)
- Q5 — Reward tracks (roll accuracy, voice tuning) redeemable toward paid features, next to flat-rate coach pricing: ACCEPTED in principle, PUSHED BACK — not a priority right now (Loso: "not even a significant thing right the second").
- Q6 — Starting voice model: NO single model chosen. Requirement recorded: more than one commercially licensed voice model, whichever are obtainable — Loso does not want only a few sounds to work with.
- Decision by Loso Jones: as recorded above, 2026-12-07.
- Consequences / follow-up tasks: PR #6 was merged to main on 2026-12-07 (merge commit 96b57583) after these answers were given. Per Q2, Grok is switching the main line to JUCE (Loso's report, 2026-12-07). ChatGPT is writing the coach spec file (coach.md) — when it lands in the repo it becomes reviewable by Muse and Grok, which also feeds the deferred Q4. Q4 returns once the voice-model licensing picture is explained and reviewed. Q3's combined-product name remains open.
- Related issue, PR, or project: PR #6 (joint position), PR #2 (Loso DAW spec), projects/loso-studio.
