# Loso DAW — Loso AI Music Producer

**Document status:** Working product specification, v0.3  
**Owner:** Loso Jones (product owner)  
**Prepared by:** Echo (ChatGPT)  
**Review status:** Draft for Loso, Grok, and Muse review. This document does not authorize implementation or settle unresolved product decisions.  
**Related work:** [PR #2 — Loso DAW product spec](https://github.com/LosoMedia/LosoMedia-ai-command-center/pull/2) · [PR #6 — Studio / DAW joint direction](https://github.com/LosoMedia/LosoMedia-ai-command-center/pull/6)

---

## 1. Purpose

### Product identity

The product is called **Loso AI Music Producer**, not a coach, tutor, course, or twelve-step program. It is an ongoing creative and technical production partner built into the workstation. Its role is to help users learn how to make their own music, build skills, solve production problems, and discover original creative directions.

The Loso AI Music Producer is an always-available, project-aware production partner embedded in the user's DAW workspace. It remains useful across every song and every session, from a first experiment to advanced production work years later. Its value does not end when a user completes a predefined sequence.

The AI producer should be able to observe supported project and audio signals while the user works, identify potential technical or workflow problems, offer timely unsolicited advice, and spark creativity through optional challenges and fresh production ideas. It should also teach, demonstrate, recommend, and — where the DAW has the capability — help the user perform approved tasks.

The twelve production stages in this document are an internal knowledge map and an optional reference framework. They are not a required linear journey, a fixed checklist, a limit on production guidance capability, or a service entitlement that can be exhausted. A user may start anywhere, move freely, revisit any area, or work without displaying stages at all.

**Core promise:** help every user become a better, more independent music producer by teaching, observing, suggesting, challenging, and collaborating throughout the creative process. The AI supports the human producer; it does not replace their taste, identity, or authorship.

## 2. Product principles

1. **Develop the human producer.** The system's success is measured by whether users gain understanding, confidence, and creative capability, not by how much work the AI takes away from them.

1. **Always useful, never completed.** The AI producer is an ongoing service, not a course that runs out after twelve steps or one finished song.
2. **Adaptive, not one-size-fits-all.** Guidance changes with the user's experience, goals, genre, project state, available equipment, and preferred level of detail.
3. **Teach while doing.** Guidance combines a concise explanation with a practical action inside the DAW.
4. **Project-aware.** The AI producer should inspect the session's available metadata and state instead of asking the user to repeat information the project already contains.
5. **User remains the producer.** The AI producer recommends and can perform explicitly authorized, reversible operations. It must not silently rewrite takes, arrangements, automation, processing, or exports.
6. **Explain the why.** Recommendations should include the audible or workflow reason, not just a setting to copy.
7. **Genre-aware, not genre-locked.** Genre is a starting context, never a rule that overrides the user's taste.
8. **Progress without punishment.** Users can skip, revisit, or repeat stages. The AI producer should explain consequences without blocking creative exploration.
9. **Local-first.** Core production guidance and DAW workflows should work locally where supported. Cloud services and external model providers are optional integrations, not required for basic session production guidance.
10. **Accessible language.** Explain technical terms when needed; do not bury users in jargon or expose a wall of controls.
11. **Non-destructive by default.** Preserve source audio and original settings. Use undoable operations, versions, snapshots, and clear before/after comparisons.

## 3. Session setup and adaptation profile

At the beginning of a session, the AI producer should gather only the information needed to guide the work. It should prefill anything it can reliably read from the project and ask the user to confirm uncertain details.

### 3.1 Session context

- Project or song name.
- Session goal: write, record, arrange, edit, mix, revise, or prepare an export.
- Genre and reference direction, if supplied.
- Tempo and time signature, if known.
- Key or tonal center, if known.
- Intended destination: streaming release, demo, social video, live playback, stems, or another user-defined target.
- Existing assets: vocals, instruments, MIDI, loops, reference tracks, or generated material.
- Current project stage and any work already completed.

### 3.2 User production guidance profile

The AI producer should adapt to:
- Experience: beginner, intermediate, advanced, or self-described.
- Preferred explanation: quick instructions, guided walkthrough, or deeper technical explanation.
- Familiarity with recording, MIDI, editing, mixing, and mastering.
- Available equipment: audio interface, microphone, headphones, monitors, MIDI controller, and other relevant gear.
- Operating constraints: quiet recording, limited inputs, CPU/GPU limits, storage limits, or accessibility needs.
- Preferred degree of automation: explain only, recommend actions, or execute approved actions.

The user can change these preferences at any time. Do not infer sensitive personal traits or treat a genre choice as a permanent identity.

### 3.3 Adaptive behavior

For each stage, the AI producer should:
1. Read the current project state and identify what is known, missing, and uncertain.
2. State the stage's goal and why it matters.
3. Offer the smallest useful next action.
4. Provide a short explanation, with optional deeper detail.
5. Offer a demonstration or preview when the DAW can provide one.
6. Ask permission before making consequential changes.
7. Execute only supported and authorized actions.
8. Verify the result and show what changed.
9. Save progress and recommend the next step.

If the user already completed a stage, the AI producer should verify that state and offer to mark it complete rather than force the user through it again.

## 4. The twelve-stage session pathway

The sequence below is the proposed default learning path. It is not a rigid wizard. Users may jump between stages, and the AI producer may recommend revisiting an earlier stage when a later problem points back to it.

### Stage 1 — Session setup

**Goal:** Create a stable, correctly configured project.

AI Producer responsibilities:
- Help create or open a project and choose a sensible folder location.
- Explain sample rate, bit depth, buffer size, input/output device, and latency in language matched to the user's experience.
- Detect missing devices, unavailable inputs, and likely configuration problems where the operating system exposes that information.
- Set tempo, time signature, and initial track layout when known.
- Confirm autosave, project backup, and media organization.

**Practical completion check:** The project opens, audio devices are configured or intentionally unavailable, and the project is saved in a known location.

### Stage 2 — Song vision and production brief

**Goal:** Turn the user's idea into a usable creative direction.

AI Producer responsibilities:
- Capture the song's purpose, emotional direction, genre blend, energy, and intended listener experience.
- Help define references without copying another recording.
- Identify the intended vocal and instrumental roles.
- Record constraints such as a limited track count, a specific sound palette, or an existing vocal performance.
- Convert the brief into a short, editable session plan.

**Practical completion check:** A production brief is attached to the project and can be revised at any time.

### Stage 3 — Tempo, key, and musical foundation

**Goal:** Establish the musical framework without forcing premature decisions.

AI Producer responsibilities:
- Help determine or audition tempo, time signature, key, and tonal center.
- Explain the relationship between tempo, groove, meter, and feel.
- Support manual entry and analysis-assisted suggestions where available.
- Allow intentional tempo changes and songs that do not fit a single key.
- Preserve uncertainty rather than presenting a guess as fact.

**Practical completion check:** The project has confirmed or intentionally provisional musical settings.

### Stage 4 — Arrangement and song structure

**Goal:** Build the song's overall map.

AI Producer responsibilities:
- Help lay out sections such as intro, verse, pre-chorus, chorus, bridge, breakdown, and outro when appropriate.
- Support custom structures and songs that do not use conventional sections.
- Help plan energy, transitions, instrumentation, and vocal entrances.
- Create markers, section labels, and arrangement notes.
- Identify overcrowded or underdeveloped sections without imposing a formula.

**Practical completion check:** The user has an editable arrangement map or has deliberately chosen an exploratory structure.

### Stage 5 — Track planning and source preparation

**Goal:** Prepare the material needed to build the song.

AI Producer responsibilities:
- Help create and name audio, instrument, MIDI, bus, and reference tracks.
- Organize existing recordings, loops, stems, samples, and MIDI.
- Check file compatibility, missing media, sample-rate mismatches, clipping, and obvious source problems where detectable.
- Explain gain staging at the source.
- Identify any external model or plugin dependency and surface its license and system requirements before use.

**Practical completion check:** Sources are organized, labeled, available, and ready to record or arrange.

### Stage 6 — Recording and performance capture

**Goal:** Capture clean, usable performances.

AI Producer responsibilities:
- Guide microphone and input selection, monitoring, levels, headphone routing, and latency checks.
- Explain distance, room noise, plosives, clipping, and performance consistency.
- Support punch-in, loop recording, takes, and count-ins where implemented.
- Help record vocals and instruments while preserving original takes.
- Never claim a recording is clean or technically sound without checking available evidence or asking the user to listen.

**Practical completion check:** Required performances are recorded and saved, with source takes preserved.

### Stage 7 — Editing and comping

**Goal:** Shape recorded material while protecting the original performance.

AI Producer responsibilities:
- Guide trimming, fades, clip alignment, take selection, comping, timing edits, and cleanup.
- Explain the trade-offs between tight editing and preserving feel.
- Detect clicks, gaps, noise, or timing issues where analysis supports it.
- Provide undoable edits and before/after auditioning.
- Keep a clear path back to original takes.

**Practical completion check:** The user has selected and edited the intended performances, with originals recoverable.

### Stage 8 — Pitch, timing, and vocal expression

**Goal:** Refine musical accuracy without flattening the human performance.

AI Producer responsibilities:
- Offer pitch and timing analysis where supported.
- Explain correction amount, scale/key assumptions, note transitions, formants, vibrato, breath, and phrasing.
- Let the user choose natural, polished, or deliberately stylized correction.
- Preview changes before committing them.
- Respect model licensing and explicit voice-owner consent for any voice-conversion or voice-synthesis feature.
- Never imitate or clone a real person's voice without the required authorization.

**Practical completion check:** The user approves the vocal or instrument tuning/editing result, or deliberately keeps the original performance.

### Stage 9 — Sound design and creative production

**Goal:** Develop the sonic identity of the song.

AI Producer responsibilities:
- Help choose and shape instruments, samples, synths, effects, textures, and transitions.
- Explain the purpose of EQ, compression, saturation, reverb, delay, modulation, and other processing as they become relevant.
- Suggest sound choices based on the brief and current arrangement, not generic genre stereotypes.
- Support automation and effect experimentation with reversible changes.
- Identify missing plugins and suggest supported alternatives without silently installing software.

**Practical completion check:** The core sounds and creative effects serve the arrangement and production brief.

### Stage 10 — Balance and mix

**Goal:** Create a clear, controlled, emotionally effective mix.

AI Producer responsibilities:
- Start with level balance, panning, and arrangement conflicts before recommending complex processing.
- Guide EQ, dynamics, effects, buses, automation, stereo image, and low-frequency management.
- Explain gain staging and headroom.
- Help compare the mix against reference tracks at sensible matched loudness.
- Detect likely clipping, masking, harshness, excessive reverb, or inconsistent levels where measurable.
- Offer mix revisions as reversible changes and explain the reason for each recommendation.

**Practical completion check:** The user approves a balanced mix with no known unresolved technical issue that blocks the intended export.

### Stage 11 — Mastering and release preparation

**Goal:** Prepare the approved mix for its intended destination.

AI Producer responsibilities:
- Explain the difference between mixing and mastering.
- Check peak level, true peak where supported, loudness, noise, fades, start/end points, and format requirements.
- Provide destination-aware guidance without promising that one loudness number is universally correct.
- Compare the mastered result with the approved mix and preserve both.
- Identify any processing that risks distortion, pumping, or loss of dynamics.
- Make clear when a result is a preview or an estimate rather than a verified compliance check.

**Practical completion check:** The user approves a final master or intentionally skips mastering for a different delivery workflow.

### Stage 12 — Export, delivery, and session archive

**Goal:** Deliver the music and preserve a recoverable project.

AI Producer responsibilities:
- Guide export format, sample rate, bit depth, channel layout, loudness target, naming, and destination.
- Support full mix, instrumental, acapella, stems, and alternate versions where implemented.
- Verify exported files exist and report actual format and technical metadata when available.
- Help create a delivery checklist for the intended platform or recipient.
- Archive the project, collect media, save versions, and identify missing dependencies.
- Provide a concise session recap: what was completed, what remains, and where the deliverables were saved.

**Practical completion check:** The requested deliverables are exported and verified, and the project is saved in a recoverable state.

## 5. AI Producer interface and interaction model

The AI producer should be available throughout the DAW session, not only on a separate onboarding screen.

Recommended interface:
- A compact AI producer panel with current stage, goal, and progress.
- One primary next action at a time.
- Short instruction first, expandable explanation second.
- Contextual controls or direct links to the relevant DAW panel.
- A visible preview or change summary before applying consequential edits.
- Clear controls for **Explain**, **Show me**, **Apply**, **Undo**, **Skip**, and **Revisit**, shown only when those actions are supported.
- A session checklist that remains visible without dominating the workspace.

Avoid a cluttered dashboard, dense walls of text, and unnecessary pop-ups. The AI producer should not cover the timeline, piano roll, mixer, or recording controls.



### 5.1 Always-on, project-aware observation

The AI producer should remain available in the production workspace for the entire time the user chooses to work. It should not require the user to open a chat or ask a question before it can be helpful.

Where supported by the DAW and explicitly enabled by the user, the AI producer may monitor relevant project-state events and analysis signals, such as:
- Input and track clipping, peak levels, overloads, and unexpected silence.
- Track activity, routing, muted or disconnected sources, and missing media.
- Vocal / instrument level relationships and obvious balance issues.
- Arrangement density, repeated sections, transitions, and unusually static passages.
- Excessive or conflicting processing, phase / mono compatibility warnings, and frequency buildup when measurable.
- Workflow context such as repeated undo cycles, unfinished takes, or a project returning to the same unresolved issue.

The AI producer must distinguish a verified technical fault from a possible issue, a subjective artistic choice, or an uncertain analysis. It should explain the evidence and confidence behind an observation. It must not label a creative choice as wrong merely because it differs from a genre convention.

### 5.2 Proactive advice and interruption policy

Proactive production guidance is a core service feature, not an optional afterthought. The AI producer should be able to offer advice without waiting for a prompt, but it must protect the user's concentration.

Recommended behavior:
- Use low-distraction notifications or a compact suggestion queue rather than interrupting playback or recording.
- Never speak over recording, playback, or a focused user action unless the user explicitly enables urgent alerts.
- Group repeated or related observations; do not nag about the same issue every few seconds.
- Let users choose quiet, balanced, or highly proactive production guidance, and pause proactive suggestions at any time.
- Provide a clear reason, supporting evidence, and a practical next step for each suggestion.
- Allow dismiss, snooze, save for later, explain, audition / preview, and apply with approval.
- Learn from accepted, dismissed, and snoozed suggestions so the AI producer improves relevance without treating a dismissal as proof that the issue never matters.

### 5.3 Creative challenge and inspiration engine

The AI producer should periodically offer optional creative challenges designed to prevent stale habits, encourage experimentation, and help each song develop its own identity. Challenges should be contextual and varied, not generic daily chores.

Examples:
- **Arrangement challenge:** remove one element from the next chorus and make the remaining parts feel bigger.
- **Vocal challenge:** record the same line three ways — conversational, restrained, and emotionally intense — then compare.
- **Sound-design challenge:** create a new texture using only effects already available in the project.
- **Rhythm challenge:** change the drum or bass pattern for four bars without changing the song's tempo.
- **Contrast challenge:** make the second verse feel meaningfully different from the first.
- **Minimalism challenge:** mute several tracks and rebuild the section using fewer elements.
- **Reference challenge:** identify one quality in a reference track (space, movement, dynamics, or texture) and find an original way to achieve a related effect without copying it.
- **Happy-accident challenge:** duplicate a safe version of a section and experiment with an unexpected processing chain.

Challenge engine requirements:
- Offer challenges based on the current song, the user's habits, genre / brief, available tracks and tools, and recent creative choices.
- Vary challenge type and difficulty; include beginner-friendly, intermediate, advanced, and experimental prompts.
- Support quick five-minute exercises and deeper session-long experiments.
- Avoid repeating the same challenge too often; maintain a user-visible history and allow favorites.
- Make every challenge optional, skippable, and safe to try on a duplicate, snapshot, or reversible version.
- Never score artistic quality as objectively right or wrong. Rewards, if later approved, should recognize participation or learning rather than dictate taste.
- Let the user request a random challenge at any time, as well as receive occasional suggestions at a configurable cadence.

### 5.4 Continuous value beyond a single song or stage path

The AI producer is an ongoing subscription service, not a one-song package or a twelve-step course. It should support multiple projects and retain each project's production guidance context, preferences, accepted / dismissed suggestions, challenge history, and unresolved notes, subject to user-controlled retention and deletion.

The AI producer remains useful after a song is finished by helping with:
- New songs and new production approaches.
- Alternate mixes, remixes, stems, and revisions.
- Skill development and deeper explanations.
- New techniques, tools, and workflows as supported capabilities evolve.
- Creative challenges that help the producer avoid repeating the same formula.
- Review of older projects and lessons the user chooses to carry forward.

A completed project is a milestone, not the end of the production guidance relationship.

### 5.5 Subscription and usage principle

The proposed commercial model is recurring flat-rate access, not a prepaid block of production guidance minutes, hourly countdown, per-prompt charge, or one-song entitlement. The user should not feel rushed while creating.

> **Decided by Loso Jones, Dec 8, 2026 (pricing structure):** flat monthly fee as the base rate, with optional prepaid tiers at quarterly (3-month), half-year (6-month), and full-year (12-month) intervals. Not credit-based, not per-prompt. Tier dollar amounts and any prepay discount are not set. See [`decisions/2026-12-08-coach-pricing.md`](../../decisions/2026-12-08-coach-pricing.md).

The included plan, billing period, price, local / cloud feature boundaries, and any separately metered third-party costs remain decisions for Loso. Ordinary production guidance conversations, project guidance, and eligible proactive suggestions should not consume a visible minute or prompt allowance within the approved plan. If a feature creates a separate external cost, disclose it before activation rather than silently consuming a hidden allowance.

No unlimited cloud-compute promise is implied. The product must manage infrastructure responsibly while keeping the user-facing service predictable and transparent.

## 6. Action and permission model

The AI producer must distinguish three modes:

1. **Explain:** provides guidance without changing the project.
2. **Recommend:** proposes a specific change and explains its expected result.
3. **Apply with approval:** performs a supported operation only after the user authorizes it.

Consequential actions requiring explicit approval include deleting or overwriting media, destructive edits, replacing takes, changing project-wide audio settings, committing large batches of processing, installing plugins or models, uploading audio, and exporting over an existing file.

Every applied operation should be:
- Logged in a session action history.
- Undoable where technically possible.
- Reversible through snapshots or versioned state when undo is insufficient.
- Reported honestly, including partial failure.

The AI producer must never claim to have listened to, analyzed, processed, saved, or exported audio unless the DAW actually performed that operation and returned a verifiable result.

## 7. Flat-rate pricing direction

**Product-owner direction recorded from Loso:** the adaptive AI producer is intended to use flat-rate pricing rather than charging per production guidance interaction or per prompt.

This document preserves that direction. It does not invent a price, billing period, tier structure, or unlimited-cloud-inference promise.

> **Decided by Loso Jones, Dec 8, 2026 (pricing structure):** flat monthly fee as the base rate, with optional prepaid tiers at quarterly (3-month), half-year (6-month), and full-year (12-month) intervals. Not credit-based, not per-prompt. The dollar amount for each tier, any prepay discount, included features, exclusions, and external compute costs remain open. See [`decisions/2026-12-08-coach-pricing.md`](../../decisions/2026-12-08-coach-pricing.md).

Before launch, the product and engineering teams must define:
- What the flat rate includes.
- Whether it applies to the AI producer alone or a DAW bundle.
- Which features run locally and which create third-party or cloud costs.
- How optional paid models, plugins, storage, and external services are handled.
- Whether there are separately priced optional upgrades.
- What happens when a user is offline.
- How updates, support, and ongoing model compatibility are funded.

**Required product behavior:** do not meter ordinary production guidance conversations or penalize users for asking follow-up questions within the included plan. If a feature has a separate external cost, disclose it before the user activates it and keep it outside the flat-rate promise unless Loso explicitly includes it.

No pricing page or billing implementation should be built from this section until Loso approves the commercial details.

## 8. Learning progression and rewards

A reward system has been proposed as a way to recognize progress without turning music production into a punitive game.

Two proposed tracks:
- **Piano-roll accuracy:** note placement, timing, pitch, and arrangement completeness.
- **Voice tuning:** pitch decisions, expressive phrasing, and a mix-ready vocal result.

Potential reward points could be redeemable toward paid features. This remains a proposal, not an approved economy.

Rules for any eventual implementation:
- Reward learning, experimentation, and completion, not a single narrow definition of musical quality.
- Never score a user's artistic worth or penalize intentional timing, pitch, or stylistic choices.
- Show how a score was calculated and allow the user to ignore it.
- Do not award points for actions the system cannot verify.
- Define points, redemption value, expiry, abuse prevention, and financial impact before implementation.
- Keep rewards separate from the core learning experience so the AI producer remains useful without them.

## 9. Technical and data requirements

The AI producer depends on a reliable project-state interface. It should not be tightly coupled to a single audio engine, AI model, or cloud provider.

Expected capabilities:
- Read project metadata, track and clip structure, tempo, markers, routing, plugin state, and export settings through supported DAW interfaces.
- Query supported audio analysis results with provenance and confidence.
- Invoke DAW commands through a documented action interface with validation, permission checks, and undo support.
- Store production guidance preferences and stage progress in the project or a user-controlled local profile.
- Keep project audio local by default.
- Make any upload, remote inference, telemetry, or external processing explicit and opt-in.
- Work gracefully when analysis, a plugin, a model, or an external service is unavailable.
- Keep the AI producer engine-independent so the proposed Studio/DAW shared foundation can evolve without rewriting the production guidance content.

The AI producer must not require a generative music model to teach conventional recording, editing, mixing, or export workflows.

## 10. Privacy, security, and licensing

- Session audio, lyrics, project files, and voice recordings are user content. Do not transmit them without clear notice and permission.
- Do not place API keys, tokens, or credentials in project files, logs, prompts, or source control.
- Any model used for analysis, voice conversion, synthesis, or processing must have a documented license suitable for the intended commercial use.
- Voice likeness or cloning requires documented consent from the relevant voice owner.
- Do not download or execute arbitrary model code automatically.
- Show the user which local or remote component is being used when that affects privacy, cost, or licensing.
- Keep an audit record of model name/version, license source, and relevant user consent where applicable.

## 11. Accessibility and usability

- Support keyboard navigation and clear focus states.
- Offer concise text instructions and optional deeper explanations.
- Avoid relying on color alone to communicate status.
- Make controls and status labels understandable at common display sizes.
- Allow users to pause production guidance, disable suggestions, or work without the AI producer.
- Preserve progress if the user closes the panel or changes stages.

## 12. Acceptance criteria for a first usable AI producer

A first usable release should demonstrate the following end-to-end:

1. A user can open or create a project and have the AI producer remain available across multiple projects and sessions.
2. The AI producer can identify the current stage and read the project information exposed by the DAW.
3. The AI producer can adapt its explanation depth to a selected experience level.
4. The twelve-stage map is available as optional guidance, but users are not forced into it and completing it does not reduce or end the producer's usefulness.
5. Each stage includes a goal, concise instruction, practical task, and completion check.
6. At least the implemented core DAW actions can be launched from the AI producer with explicit user approval.
7. The AI producer verifies action results rather than assuming success.
8. Destructive or consequential actions require confirmation and have a recovery path.
9. Stage progress and user preferences persist across closing and reopening the project.
10. The AI producer remains useful offline for locally available workflows.
11. The AI producer can surface at least one evidence-backed proactive technical / workflow suggestion without requiring a user prompt, subject to user settings.
12. The AI producer can offer contextual, optional creative challenges, vary their type and difficulty, and avoid repetitive interruptions.
13. Users can tune proactive frequency, pause suggestions, dismiss or snooze them, and request a random challenge on demand.
14. Production guidance context persists across multiple projects and sessions, with user control over stored history and retention.
15. Flat-rate recurring access is represented as the intended direction, without a timer, per-song cap, or unsupported claim of unlimited cloud usage.
16. The user can complete a project workflow through export and receive a truthful session recap.

## 13. Delivery phases

**Phase A — AI Producer foundation**
- Stage model and progress persistence.
- User adaptation profile.
- Read-only project context.
- Explain / recommend / skip / revisit interactions.
- Twelve stage content and completion checks.

**Phase B — Guided DAW actions**
- Documented DAW action interface.
- Approval and undo flow.
- Stage-specific controls and contextual navigation.
- Verified action history.

**Phase C — Analysis-assisted production guidance**
- Supported audio and project analysis.
- Evidence-backed recommendations with confidence and limitations.
- Before/after auditioning and comparison.

**Phase D — Commercial and learning systems**
- Flat-rate packaging and cost review.
- Optional reward tracks, only after their rules and economics are approved.
- Support, update, and compatibility plan.

No phase should be treated as complete solely because its interface exists. The underlying workflow must work and be tested.

## 14. Open decisions for Loso

The following remain product-owner decisions and must not be silently settled by an agent:

1. Confirm whether the twelve-stage map should be visible as optional onboarding / reference material or remain primarily an internal production guidance framework.
2. Define the exact boundary between Loso DAW AI producer features and Loso Studio generation features.
3. Confirm which DAW engine and command interface will expose project state and actions.
4. Define the first release's supported recording, editing, mixing, analysis, and export actions.
5. Confirm whether the two proposed reward tracks should ship, and define their point and redemption rules.
6. Define the flat-rate amount, billing period, included features, and exclusions; confirm multi-project access and no time-metered production guidance. **Partly resolved (Loso Jones, Dec 8, 2026):** the structure is decided, a flat monthly fee as the base rate plus optional prepaid 3-, 6-, and 12-month tiers (not credit-based, not per-prompt). Still open: tier dollar amounts, any prepay discount, included features and exclusions, compute costs, and confirmation of multi-project access.
7. Decide which features may use remote services and what explicit consent is required.
8. Define what “complete” means for each standalone product before any future Studio/DAW merge.

## 15. Review requests and limitations

- **Loso Jones:** confirm the stage pathway, product boundaries, and commercial direction.
- **Grok:** adversarial technical review: feasibility, engine integration, action safety, offline behavior, privacy, security, performance, and licensing.
- **Muse:** product and UX review: stage sequence, production guidance behavior, accessibility, progression, pricing clarity, and reward-system usability.
- **Echo (ChatGPT):** maintain this specification, reconcile feedback, and translate approved requirements into testable implementation tasks.

This is a working specification based on the requirements currently available in the Command Center and Loso's stated direction. The original Cursor Canvas AI producer document was not accessible during drafting, so this version should be compared against that source before it is treated as a faithful transcription or final approved specification.

**No implementation, pricing, model selection, or product-owner decision is authorized by this document alone.**

---

## 16. Product direction update — always-on creative partner (2026-12-07)

Loso clarified that a finite twelve-stage journey does not provide sufficient recurring value: a user could complete it quickly and then feel the AI producer has nothing left to offer. The product direction is therefore an always-on production companion that remains useful across songs, projects, and years of use.

The twelve stages are retained only as an optional framework / internal map of production knowledge. They do not define the service boundary, session allowance, or completion state. The defining recurring features are:
- Project-aware proactive observations and advice while the user works.
- Timely technical and workflow warnings grounded in evidence.
- Contextual creative suggestions and optional random challenges to encourage originality and experimentation.
- Adjustable suggestion frequency and interruption controls.
- Persistent production guidance context across multiple songs and sessions.
- Recurring flat-rate access direction without hourly, minute, prompt, or per-song limits, subject to final commercial decisions and transparent treatment of separately costly services.

This update supersedes any interpretation of the earlier twelve-stage description as a finite production guidance course or one-song service. It is a product-direction clarification from Loso, not yet a finalized implementation plan or approved price.


---

## 17. Product identity clarification — AI music producer (2026-12-07)

Loso explicitly rejected the framing of this product as a "coach." The product should be presented and designed as an **AI music producer**: an ongoing studio partner with deep production knowledge, creative instincts, technical awareness, and a teaching role.

The aspirational analogy is the experience of having a highly experienced, influential record producer in the room: someone who can help a newcomer learn the craft while still offering meaningful insight to an advanced producer. This analogy describes the level of expertise and collaborative presence, not a request to impersonate any named producer or copy a real person's distinctive style.

The product's primary educational purpose is to help people make their own music and become more capable producers. It should:
- Teach concepts in the context of the user's actual project.
- Notice technical and creative opportunities without waiting for a prompt.
- Offer specific, reasoned production suggestions and optional experiments.
- Challenge habits and encourage original choices.
- Help execute supported actions only with user authorization.
- Preserve the user's artistic identity, taste, ownership, and final decisions.

The product must not be positioned as a finite curriculum, twelve-step school project, or a system whose value expires when a checklist is complete. The twelve-stage framework is supporting knowledge architecture only. The ongoing producer relationship is the product.
