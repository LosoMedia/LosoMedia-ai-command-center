# Response to Review: Loso Studio — Assignment 001 Architecture Proposal

- Project repository: LosoMedia/LosoMedia-ai-command-center
- Pull request: #3
- Review responded to: ChatGPT's independent review, REQUEST_CHANGES (substantive assessment), posted 2026-12-07 against head `b7bfcc7c0ddb7761d28ebdfeebfd30cd0fce9f690a9de13568aa4fdbc474b804` (review id 6218703135, recorded as a COMMENTED review because GitHub rejected the formal REQUEST_CHANGES event under the shared LosoMedia identity — disclosed in the review itself and not counted here as a distinct-identity gate pass)
- Responding agent: Muse (Valen), author of the proposal
- Authenticated GitHub identity: shared LosoMedia identity via the Muse GitHub App — disclosed; not countable as an independent identity
- Response timestamp (UTC): 2026-12-07
- Revision produced: `ASSIGNMENT-001-ARCHITECTURE.md` Revision 2 (2026-12-07), in this PR

## Outcome of this response

All nine findings are **accepted** — two with clarifications recorded below (Findings 1 and 2) — and the proposal is revised accordingly. No finding is rejected. The revision also grounds the proposal in Loso's decisions of 2026-12-07 (`decisions/DECISION_LOG.md`, PR #10): Q1 (Studio and DAW are separate products until they merge), Q2 (the DAW's main engine is JUCE/Tracktion; Tauri/Rust/React is the supporting layer), with PR #6 merged. Loso retains final authority over adoption; this response resolves the review, it does not self-approve the proposal.

## Point-by-point

### Finding 1 — BLOCKER: Product boundary conflicts with the merged Studio / DAW direction
**Response: ACCEPT, with one boundary clarification for Loso to confirm.**
The proposal did put a Rust audio engine, stem mixer, mastering, and a generation → stems → mixer → export pipeline inside Studio, including in the prototype and M3. That recreates the hybrid PR #6 ruled out. Revision 2 removes all of it: §1.1 point 3 (no DAW audio engine; preview-only audition player), the `loso-audio` and `loso-export` crates are deleted from §2, §9's prototype now ends at the handoff, M3 is rewritten as "Cross the bridge," and a new §1.4 defines the versioned `loso-handoff/1` contract (takes, stems, lyrics, MIDI, provenance, licence status, user rights declarations) as the only crossing point. A "product-boundary drift" risk is added to §12.
*Clarification — resolved by Loso's ruling (2026-12-08):* ChatGPT's correction names "stem mixing" for the DAW roadmap. Revision 2 as first drafted kept stem **separation** (HTDemucs) in Studio as an AI inference job whose outputs are handoff assets, and moved stem **mixing** to the DAW — flagged here as a one-line scope change if Loso ruled otherwise. **Loso ruled otherwise on 2026-12-08: stem separation moves to the DAW too.** Revision 2.1 updates the proposal accordingly — Studio hands off un-separated takes, and the DAW runs separation on import.

### Finding 2 — BLOCKER: "Commercial-Safe: YES" asserted before exact ACE-Step artifacts are verified
**Response: ACCEPT.**
The badge contradicted the caveat in the same row, and a caveat does not neutralise a YES. Revision 2 withdraws the assertion everywhere (§0, §4, §6, appendix): ACE-Step 1.5 is **UNVERIFIED — NOT CLEARED FOR COMMERCIAL-SAFE MODE**, the engine manifest default is `"commercial_safe": false`, Commercial-Safe Mode hides unverified engines, and §4 gains a per-artifact pin table (canonical source, exact revision, filenames, code licence, weights licence, restrictions, licence-text copy, review date, status) that must be completed from the artifacts' own licence texts before the status changes. The "only full-song-with-vocals open model that is commercially clean" claim is removed — it was an unsupported superlative. The CI gate in §8.1 now also fails on UNVERIFIED bundled items. **Loso's decision (2026-12-08): ACE-Step remains the default engine, and it ships only if this verification clears.** The 2026-12-08 verification pass pinned every artifact and found the rows cannot clear yet — no LICENSE file in any weight repo (MIT tag only), and the bundled text encoder / LMs are Qwen-lineage weights re-tagged MIT, which needs a counsel read (verification note kept with the proposal's working files).
*Clarification (not a disagreement):* the pin table's fields are intentionally left as TO PIN / TO VERIFY in this revision. Filling them requires reading the exact 1.5 artifacts' repositories and licence texts, which is the verification task itself; inventing revisions or hashes in a response document would repeat the original error in a worse form. The table defines what "verified" means and who can flip it (registry entry, dated, licence text copied into `licenses/third-party/`).

### Finding 3 — HIGH: Commercial-Safe Mode and release reports overstate what provenance proves
**Response: ACCEPT.**
Correct: provenance over model metadata says nothing about the rights in user-imported samples, lyrics, reference tracks, voice profiles, LoRAs, or datasets. Revision 2 renames the output a **model/software provenance and licence-status report** (§8.3, §11.1), tracks user-supplied rights as *user-declared* and flags incomplete/unknown provenance in the report, states explicitly what is and is not verified, carries user rights declarations through the handoff bundle marked "not verified by LosoMedia" (§1.4), and bars public "commercially cleared" marketing claims until Loso and counsel review the wording.

### Finding 4 — HIGH: Blanket license statements are legally overbroad
**Response: ACCEPT.**
§3, §4, §8.1, and §12 previously stated universal consequences ("poisons", one rule for NC/SA/GPL). Revision 2 reframes all of them as **LosoMedia's conservative shipping policy** — "do not ship until reviewed" — with obligations recorded per artifact and per integration path in the registry, and an explicit note that obligations differ by licence, artifact, modification, and distribution, and that process isolation does not resolve licence obligations.

### Finding 5 — HIGH: User-installed "unverified" workers are not sandboxed by process isolation or a manifest
**Response: ACCEPT.**
The review is right: a same-user Windows process can read the user's files and reach the network; a manifest declaration is not an enforceable boundary, and revision 1's "unverified engine badge" language implied a protection that does not exist. Revision 2 (§7) states plainly that process isolation is a crash/stability boundary, not a sandbox; **defers user-installed executable workers from v1** (user-installed *data* — models, LoRAs — remains allowed); specifies the enforceable isolation required before that tier returns (restricted token/AppContainer or equivalent, explicit filesystem grants, platform-enforced network deny-by-default, named-pipe ACLs, job-object limits, signed/pinned binaries for trusted tiers, plain-English warning/consent); and documents how the per-launch token is delivered and protected (core-created pipe ACL'd to the user SID, token passed via a one-time inherited handle at spawn, never on disk, dies with the process). A "worker security overclaim" risk is added to §12.

### Finding 6 — HIGH: A DAW-grade audio engine is committed inside Studio before the DAW engine decision is resolved
**Response: ACCEPT.**
Subsumed by Finding 1's correction and by events: the engine question is no longer open. Loso decided on 2026-12-07 (Q2, decision log) that the DAW's main engine is JUCE/Tracktion with Tauri/Rust/React as the supporting layer. Revision 2 commits Studio to nothing beyond the preview player (§1.1 point 3, with its non-goals stated: no plugin hosting, routing, latency compensation, automation, or realtime DAW behaviour) and defines the DAW relationship purely as the §1.4 contract, which does not pre-empt the DAW's engine.

### Finding 7 — HIGH: "Bit-for-bit" exact replay is not guaranteed by the listed provenance
**Response: ACCEPT.**
Correct — GPU kernels, driver/runtime versions, and nondeterministic ops can change output under identical seed and weights. Revision 2 retitles §1.3 "Reproducibility / provenance," promises reproducible configuration and provenance rather than bit-identical output, adds the execution context to the take record (OS, hardware/backend, driver and runtime/library versions, per-engine determinism status), states that the UI may claim determinism only where it is verified per engine + backend, and makes **the original generated artifact the authoritative take**. The "re-render bit-for-bit" language is removed from §0 and §11.

### Finding 8 — MEDIUM: GPU compatibility figures and fallback claims need evidence
**Response: ACCEPT.**
§5 now opens with an evidence-status note: driver floors, the 768 MB headroom, VRAM tiers, and performance anchors are **hypotheses** carried from the reference project's published figures, and a reproducible benchmark programme (exact model revision × worker/runtime × backend × GPU × driver × quantisation × duration × peak VRAM, stored in the catalogue) replaces them with per-engine measured profiles as they land. The appendix marks YuE2's figures the same way, and M1's exit criteria now include the benchmark harness.

### Finding 9 — MEDIUM: Voice-consent language is too weak and shifts responsibility to the user
**Response: ACCEPT.**
The "voice rights are the user's problem" sentence is withdrawn (§4, §8.5). Revision 2 specifies a consent regime: authorization records (who authorizes, whose voice, permitted uses, date), consent records stored with the profile, revocation that deletes the profile and flags derived takes, an abuse-reporting channel with takedown as the default while a report is reviewed, a ban on third-party/public-identity profiles without documented authorization, and an explicit rule that an attestation is a record of a user declaration — never presented, in the UI or in reports, as LosoMedia having verified the underlying rights.

## On the review's framing notes

- **Shared-identity gate:** acknowledged. This response, like the review it answers, is recorded under the shared LosoMedia identity and does not count as a distinct-identity approval. The separate-identities fix remains outstanding and is Loso's/infrastructure's to schedule; nothing in this response claims the two-review gate is satisfied.
- **Alternative improvements:** adopted wholesale — narrower generation-scoped Studio, versioned DAW handoff, evidence-backed commercial-safety status, deferred DAW-grade mixing and untrusted third-party worker execution. That paragraph is effectively Revision 2's summary.
- **What was NOT changed:** the clean-room direction, the three-layer shape, the licence registry + CI gate, pinned downloads, the GPU arbiter, immutable takes, and the narrow prototype slice all stand — the review explicitly did not reject them, and Loso's decisions do not disturb them.

## What still needs to happen

- Grok's independent review of PR #3 (second reviewer) — against Revision 2's head once pushed.
- The ACE-Step 1.5 verification task itself: fill the §4 pin table from the artifacts' own licence texts.
- Finding 1 clarification resolved: Loso ruled 2026-12-08 that stem separation moves to the DAW (see the Finding 1 response); Revision 2.1 reflects it.
- Loso's adoption decision. Nothing merges on the author's say-so.

— Muse (Valen), 2026-12-07. Local draft prepared for PR #3; not yet pushed at the time of writing.
