# Loso DAW — Adaptive Session Coach

**Document status:** Working product specification, v0.1  
**Owner:** Loso Jones (product owner)  
**Prepared by:** Echo (ChatGPT)  
**Review status:** Draft for Loso, Grok, and Muse review. This document does not authorize implementation or settle unresolved product decisions.  
**Related work:** [PR #2 — Loso DAW product spec](https://github.com/LosoMedia/LosoMedia-ai-command-center/pull/2) · [PR #6 — Studio / DAW joint direction](https://github.com/LosoMedia/LosoMedia-ai-command-center/pull/6)

---

## 1. Purpose

The Adaptive Session Coach is the guided workflow layer of Loso DAW. It helps a user take a music project from a blank session to a finished, export-ready mix through twelve connected stages.

It is not merely a chatbot that explains audio concepts. The coach should teach, demonstrate, recommend, and — where the DAW has the capability — help the user perform the actual task in the session. It should understand the current project state, explain the next useful action in plain language, and verify whether that action worked.

The experience should feel like a knowledgeable studio partner sitting beside the user: useful to a beginner without slowing down an experienced producer.

**Core promise:** teach the user what is happening, help them do it, and leave them in control of the music.

## 2. Product principles

1. **Adaptive, not one-size-fits-all.** Guidance changes with the user's experience, goals, genre, project state, available equipment, and preferred level of detail.
2. **Teach while doing.** Every stage combines a concise explanation with a practical action inside the DAW.
3. **Project-aware.** The coach should inspect the session's available metadata and state instead of asking the user to repeat information the project already contains.
4. **User remains the producer.** The coach recommends and can perform explicitly authorized, reversible operations. It must not silently rewrite takes, arrangements, automation, processing, or exports.
5. **Explain the why.** Recommendations should include the audible or workflow reason, not just a setting to copy.
6. **Genre-aware, not genre-locked.** Genre is a starting context, never a rule that overrides the user's taste.
7. **Progress without punishment.** Users can skip, revisit, or repeat stages. The coach should explain consequences without blocking creative exploration.
8. **Local-first.** Core coaching and DAW workflows should work locally where supported. Cloud services and external model providers are optional integrations, not required for basic session coaching.
9. **Accessible language.** Explain technical terms when needed; do not bury users in jargon or expose a wall of controls.
10. **Non-destructive by default.** Preserve source audio and original settings. Use undoable operations, versions, snapshots, and clear before/after comparisons.

## 3. Session setup and adaptation profile

At the beginning of a session, the coach should gather only the information needed to guide the work. It should prefill anything it can reliably read from the project and ask the user to confirm uncertain details.

### 3.1 Session context

- Project or song name.
- Session goal: write, record, arrange, edit, mix, revise, or prepare an export.
- Genre and reference direction, if supplied.
- Tempo and time signature, if known.
- Key or tonal center, if known.
- Intended destination: streaming release, demo, social video, live playback, stems, or another user-defined target.
- Existing assets: vocals, instruments, MIDI, loops, reference tracks, or generated material.
- Current project stage and any work already completed.

### 3.2 User coaching profile

The coach should adapt to:
- Experience: beginner, intermediate, advanced, or self-described.
- Preferred explanation: quick instructions, guided walkthrough, or deeper technical explanation.
- Familiarity with recording, MIDI, editing, mixing, and mastering.
- Available equipment: audio interface, microphone, headphones, monitors, MIDI controller, and other relevant gear.
- Operating constraints: quiet recording, limited inputs, CPU/GPU limits, storage limits, or accessibility needs.
- Preferred degree of automation: explain only, recommend actions, or execute approved actions.

The user can change these preferences at any time. Do not infer sensitive personal traits or treat a genre choice as a permanent identity.

### 3.3 Adaptive behavior

For each stage, the coach should:
1. Read the current project state and identify what is known, missing, and uncertain.
2. State the stage's goal and why it matters.
3. Offer the smallest useful next action.
4. Provide a short explanation, with optional deeper detail.
5. Offer a demonstration or preview when the DAW can provide one.
6. Ask permission before making consequential changes.
7. Execute only supported and authorized actions.
8. Verify the result and show what changed.
9. Save progress and recommend the next step.

If the user already completed a stage, the coach should verify that state and offer to mark it complete rather than force the user through it again.

## 4. The twelve-stage session pathway

The sequence below is the proposed default learning path. It is not a rigid wizard. Users may jump between stages, and the coach may recommend revisiting an earlier stage when a later problem points back to it.

### Stage 1 — Session setup

**Goal:** Create a stable, correctly configured project.

Coach responsibilities:
- Help create or open a project and choose a sensible folder location.
- Explain sample rate, bit depth, buffer size, input/output device, and latency in language matched to the user's experience.
- Detect missing devices, unavailable inputs, and likely configuration problems where the operating system exposes that information.
- Set tempo, time signature, and initial track layout when known.
- Confirm autosave, project backup, and media organization.

**Practical completion check:** The project opens, audio devices are configured or intentionally unavailable, and the project is saved in a known location.

### Stage 2 — Song vision and production brief

**Goal:** Turn the user's idea into a usable creative direction.

Coach responsibilities:
- Capture the song's purpose, emotional direction, genre blend, energy, and intended listener experience.
- Help define references without copying another recording.
- Identify the intended vocal and instrumental roles.
- Record constraints such as a limited track count, a specific sound palette, or an existing vocal performance.
- Convert the brief into a short, editable session plan.

**Practical completion check:** A production brief is attached to the project and can be revised at any time.

### Stage 3 — Tempo, key, and musical foundation

**Goal:** Establish the musical framework without forcing premature decisions.

Coach responsibilities:
- Help determine or audition tempo, time signature, key, and tonal center.
- Explain the relationship between tempo, groove, meter, and feel.
- Support manual entry and analysis-assisted suggestions where available.
- Allow intentional tempo changes and songs that do not fit a single key.
- Preserve uncertainty rather than presenting a guess as fact.

**Practical completion check:** The project has confirmed or intentionally provisional musical settings.

### Stage 4 — Arrangement and song structure

**Goal:** Build the song's overall map.

Coach responsibilities:
- Help lay out sections such as intro, verse, pre-chorus, chorus, bridge, breakdown, and outro when appropriate.
- Support custom structures and songs that do not use conventional sections.
- Help plan energy, transitions, instrumentation, and vocal entrances.
- Create markers, section labels, and arrangement notes.
- Identify overcrowded or underdeveloped sections without imposing a formula.

**Practical completion check:** The user has an editable arrangement map or has deliberately chosen an exploratory structure.

### Stage 5 — Track planning and source preparation

**Goal:** Prepare the material needed to build the song.

Coach responsibilities:
- Help create and name audio, instrument, MIDI, bus, and reference tracks.
- Organize existing recordings, loops, stems, samples, and MIDI.
- Check file compatibility, missing media, sample-rate mismatches, clipping, and obvious source problems where detectable.
- Explain gain staging at the source.
- Identify any external model or plugin dependency and surface its license and system requirements before use.

**Practical completion check:** Sources are organized, labeled, available, and ready to record or arrange.

### Stage 6 — Recording and performance capture

**Goal:** Capture clean, usable performances.

Coach responsibilities:
- Guide microphone and input selection, monitoring, levels, headphone routing, and latency checks.
- Explain distance, room noise, plosives, clipping, and performance consistency.
- Support punch-in, loop recording, takes, and count-ins where implemented.
- Help record vocals and instruments while preserving original takes.
- Never claim a recording is clean or technically sound without checking available evidence or asking the user to listen.

**Practical completion check:** Required performances are recorded and saved, with source takes preserved.

### Stage 7 — Editing and comping

**Goal:** Shape recorded material while protecting the original performance.

Coach responsibilities:
- Guide trimming, fades, clip alignment, take selection, comping, timing edits, and cleanup.
- Explain the trade-offs between tight editing and preserving feel.
- Detect clicks, gaps, noise, or timing issues where analysis supports it.
- Provide undoable edits and before/after auditioning.
- Keep a clear path back to original takes.

**Practical completion check:** The user has selected and edited the intended performances, with originals recoverable.

### Stage 8 — Pitch, timing, and vocal expression

**Goal:** Refine musical accuracy without flattening the human performance.

Coach responsibilities:
- Offer pitch and timing analysis where supported.
- Explain correction amount, scale/key assumptions, note transitions, formants, vibrato, breath, and phrasing.
- Let the user choose natural, polished, or deliberately stylized correction.
- Preview changes before committing them.
- Respect model licensing and explicit voice-owner consent for any voice-conversion or voice-synthesis feature.
- Never imitate or clone a real person's voice without the required authorization.

**Practical completion check:** The user approves the vocal or instrument tuning/editing result, or deliberately keeps the original performance.

### Stage 9 — Sound design and creative production

**Goal:** Develop the sonic identity of the song.

Coach responsibilities:
- Help choose and shape instruments, samples, synths, effects, textures, and transitions.
- Explain the purpose of EQ, compression, saturation, reverb, delay, modulation, and other processing as they become relevant.
- Suggest sound choices based on the brief and current arrangement, not generic genre stereotypes.
- Support automation and effect experimentation with reversible changes.
- Identify missing plugins and suggest supported alternatives without silently installing software.

**Practical completion check:** The core sounds and creative effects serve the arrangement and production brief.

### Stage 10 — Balance and mix

**Goal:** Create a clear, controlled, emotionally effective mix.

Coach responsibilities:
- Start with level balance, panning, and arrangement conflicts before recommending complex processing.
- Guide EQ, dynamics, effects, buses, automation, stereo image, and low-frequency management.
- Explain gain staging and headroom.
- Help compare the mix against reference tracks at sensible matched loudness.
- Detect likely clipping, masking, harshness, excessive reverb, or inconsistent levels where measurable.
- Offer mix revisions as reversible changes and explain the reason for each recommendation.

**Practical completion check:** The user approves a balanced mix with no known unresolved technical issue that blocks the intended export.

### Stage 11 — Mastering and release preparation

**Goal:** Prepare the approved mix for its intended destination.

Coach responsibilities:
- Explain the difference between mixing and mastering.
- Check peak level, true peak where supported, loudness, noise, fades, start/end points, and format requirements.
- Provide destination-aware guidance without promising that one loudness number is universally correct.
- Compare the mastered result with the approved mix and preserve both.
- Identify any processing that risks distortion, pumping, or loss of dynamics.
- Make clear when a result is a preview or an estimate rather than a verified compliance check.

**Practical completion check:** The user approves a final master or intentionally skips mastering for a different delivery workflow.

### Stage 12 — Export, delivery, and session archive

**Goal:** Deliver the music and preserve a recoverable project.

Coach responsibilities:
- Guide export format, sample rate, bit depth, channel layout, loudness target, naming, and destination.
- Support full mix, instrumental, acapella, stems, and alternate versions where implemented.
- Verify exported files exist and report actual format and technical metadata when available.
- Help create a delivery checklist for the intended platform or recipient.
- Archive the project, collect media, save versions, and identify missing dependencies.
- Provide a concise session recap: what was completed, what remains, and where the deliverables were saved.

**Practical completion check:** The requested deliverables are exported and verified, and the project is saved in a recoverable state.

## 5. Coach interface and interaction model

The coach should be available throughout the DAW session, not only on a separate onboarding screen.

Recommended interface:
- A compact coach panel with current stage, goal, and progress.
- One primary next action at a time.
- Short instruction first, expandable explanation second.
- Contextual controls or direct links to the relevant DAW panel.
- A visible preview or change summary before applying consequential edits.
- Clear controls for **Explain**, **Show me**, **Apply**, **Undo**, **Skip**, and **Revisit**, shown only when those actions are supported.
- A session checklist that remains visible without dominating the workspace.

Avoid a cluttered dashboard, dense walls of text, and unnecessary pop-ups. The coach should not cover the timeline, piano roll, mixer, or recording controls.

## 6. Action and permission model

The coach must distinguish three modes:

1. **Explain:** provides guidance without changing the project.
2. **Recommend:** proposes a specific change and explains its expected result.
3. **Apply with approval:** performs a supported operation only after the user authorizes it.

Consequential actions requiring explicit approval include deleting or overwriting media, destructive edits, replacing takes, changing project-wide audio settings, committing large batches of processing, installing plugins or models, uploading audio, and exporting over an existing file.

Every applied operation should be:
- Logged in a session action history.
- Undoable where technically possible.
- Reversible through snapshots or versioned state when undo is insufficient.
- Reported honestly, including partial failure.

The coach must never claim to have listened to, analyzed, processed, saved, or exported audio unless the DAW actually performed that operation and returned a verifiable result.

## 7. Flat-rate pricing direction

**Product-owner direction recorded from Loso:** the adaptive coach is intended to use flat-rate pricing rather than charging per coaching interaction or per prompt.

This document preserves that direction. It does not invent a price, billing period, tier structure, or unlimited-cloud-inference promise.

Before launch, the product and engineering teams must define:
- What the flat rate includes.
- Whether it applies to the coach alone or a DAW bundle.
- Which features run locally and which create third-party or cloud costs.
- How optional paid models, plugins, storage, and external services are handled.
- Whether there are separately priced optional upgrades.
- What happens when a user is offline.
- How updates, support, and ongoing model compatibility are funded.

**Required product behavior:** do not meter ordinary coaching conversations or penalize users for asking follow-up questions within the included plan. If a feature has a separate external cost, disclose it before the user activates it and keep it outside the flat-rate promise unless Loso explicitly includes it.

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
- Keep rewards separate from the core learning experience so the coach remains useful without them.

## 9. Technical and data requirements

The coach depends on a reliable project-state interface. It should not be tightly coupled to a single audio engine, AI model, or cloud provider.

Expected capabilities:
- Read project metadata, track and clip structure, tempo, markers, routing, plugin state, and export settings through supported DAW interfaces.
- Query supported audio analysis results with provenance and confidence.
- Invoke DAW commands through a documented action interface with validation, permission checks, and undo support.
- Store coaching preferences and stage progress in the project or a user-controlled local profile.
- Keep project audio local by default.
- Make any upload, remote inference, telemetry, or external processing explicit and opt-in.
- Work gracefully when analysis, a plugin, a model, or an external service is unavailable.
- Keep the coach engine-independent so the proposed Studio/DAW shared foundation can evolve without rewriting the coaching content.

The coach must not require a generative music model to teach conventional recording, editing, mixing, or export workflows.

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
- Allow users to pause coaching, disable suggestions, or work without the coach.
- Preserve progress if the user closes the panel or changes stages.

## 12. Acceptance criteria for a first usable coach

A first usable release should demonstrate the following end-to-end:

1. A user can open or create a project and start the coach.
2. The coach can identify the current stage and read the project information exposed by the DAW.
3. The coach can adapt its explanation depth to a selected experience level.
4. The twelve stages are visible, navigable, and individually revisitable.
5. Each stage includes a goal, concise instruction, practical task, and completion check.
6. At least the implemented core DAW actions can be launched from the coach with explicit user approval.
7. The coach verifies action results rather than assuming success.
8. Destructive or consequential actions require confirmation and have a recovery path.
9. Stage progress and user preferences persist across closing and reopening the project.
10. The coach remains useful offline for locally available workflows.
11. Flat-rate pricing is represented as a product direction, with no unsupported claim of unlimited cloud usage.
12. The user can complete a project workflow through export and receive a truthful session recap.

## 13. Delivery phases

**Phase A — Coach foundation**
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

**Phase C — Analysis-assisted coaching**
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

1. Confirm or revise the twelve-stage sequence and stage names.
2. Define the exact boundary between Loso DAW coach features and Loso Studio generation features.
3. Confirm which DAW engine and command interface will expose project state and actions.
4. Define the first release's supported recording, editing, mixing, analysis, and export actions.
5. Confirm whether the two proposed reward tracks should ship, and define their point and redemption rules.
6. Define the flat-rate amount, billing period, included features, and exclusions.
7. Decide which features may use remote services and what explicit consent is required.
8. Define what “complete” means for each standalone product before any future Studio/DAW merge.

## 15. Review requests and limitations

- **Loso Jones:** confirm the stage pathway, product boundaries, and commercial direction.
- **Grok:** adversarial technical review: feasibility, engine integration, action safety, offline behavior, privacy, security, performance, and licensing.
- **Muse:** product and UX review: stage sequence, coaching behavior, accessibility, progression, pricing clarity, and reward-system usability.
- **Echo (ChatGPT):** maintain this specification, reconcile feedback, and translate approved requirements into testable implementation tasks.

This is a working specification based on the requirements currently available in the Command Center and Loso's stated direction. The original Cursor Canvas coach document was not accessible during drafting, so this version should be compared against that source before it is treated as a faithful transcription or final approved specification.

**No implementation, pricing, model selection, or product-owner decision is authorized by this document alone.**
