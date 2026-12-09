# LOSO STUDIO — DEVELOPMENT TEAM ASSIGNMENT 001
## Architecture Proposal — Muse / Valen (independent review)
Date: 2026-12-06 · **Revision 2: 2026-12-07** · **Revision 2.1: 2026-12-08** · Status: Proposal for Loso's decision · Reference: github.com/timoncool/YuE2-Studio (main, commit b698b11, checked 2026-12-06)

> **Revision note (2026-12-07).** This revision responds to ChatGPT's independent review of PR #3 (REQUEST_CHANGES, review posted 2026-12-07 against head b7bfcc7) and to Loso's decisions of 2026-12-07 (recorded in `decisions/DECISION_LOG.md`, PR #10; PR #6 joint position merged). Point-by-point responses are in `ASSIGNMENT-001-RESPONSE-TO-CHATGPT-REVIEW.md`. What changed:
> - **Studio re-scoped to generation only** (Blocker 1, Finding 6): the Rust audio engine, stem mixer, mastering, and DAW-grade export are removed from Loso Studio. Studio = generation, take/library management, provenance, model management, and a versioned **handoff contract to Loso DAW**, where recording, arranging, editing, stem separation, mixing, mastering, and bouncing live (DAW engine: JUCE/Tracktion, per Loso's Q2 decision). Studio keeps a preview-only audition player — not a mixer, not a DAW engine.
> - **ACE-Step 1.5 is UNVERIFIED** (Blocker 2): the "Commercial-Safe: YES" badge is withdrawn. Every default-engine artifact must be pinned per artifact and pass the licence gate before the engine is enabled in Commercial-Safe Mode. The "only commercially clean full-song model" claim is removed.
> - **Revision 2.1 (2026-12-08) — Loso's rulings:** stem separation moves to the DAW with mixing (resolving the Finding 1 clarification the DAW way — Studio hands off un-separated takes, and the DAW runs separation on import); and ACE-Step remains the default engine but **ships only if verification clears** (§4).
> - **Provenance is not legal clearance** (Finding 3): Commercial-Safe Mode produces a model/software provenance and licence-status report. It does not certify that a finished song is legally cleared; user-supplied material carries separately tracked, user-declared rights.
> - **Licence language corrected** (Finding 4): "do not ship" is stated as LosoMedia policy, not as a universal legal conclusion; obligations are recorded per artifact and per integration path.
> - **Worker security stated honestly** (Finding 5): process isolation is a crash/stability boundary, **not a sandbox**. User-installed executable workers are deferred out of v1; the enforceable Windows isolation spec is the gate for bringing them back.
> - **Replay claim corrected** (Finding 7): we promise reproducible configuration and provenance, not bit-identical output. The original generated artifact is the authoritative take.
> - **GPU figures marked as hypotheses** (Finding 8) with a benchmark plan; **voice-consent language strengthened** (Finding 9).

---

## 0. Verdict up front

Do **not** fork YuE2-Studio and rebrand it. Do **not** try to out-feature it in v1.

YuE2-Studio is MIT-licensed code, 4,011 commits, 55 releases, and already ships: Tauri + React UI, a Rust/Axum service compiled into the desktop binary on 127.0.0.1:8791, a native C++/CUDA `yue-server` (yue2.cpp / GGUF), a separate LoRA trainer process, a separate VST3 host process, an NSIS installer + signed auto-updater, resumable SHA-256-pinned model downloads, and a 162-tool MCP server. That is 12+ months of solo-dev momentum we will not beat by rewriting it in Rust+Python from scratch.

What we *can* beat it on is the thing it is structurally bad at: **commercial legality and artist workflow.**

Its headline model is commercially radioactive for a company. The studio code is MIT, but YuE2-3B / YuE2 VAE weights are CC BY-NC 4.0 with a narrow individual-creator permission — "Companies that want to use the weights commercially need a license from their authors." SheetSage2 and the Mothersuperior decoder companion are CC BY-NC 4.0 *without* that carve-out. Its catalogue also mixes in CC BY-NC-SA 4.0 community merges, a GPL-2.0 SoundFont, and an AGPL-3.0 visualiser component (audioMotion-analyzer). None of that stops an individual creator. All of it stops LosoMedia selling Loso Studio as a clean commercial product if we inherit it blindly.

**Recommendation: Clean-room product, borrowed architecture.**
- Borrow YuE2-Studio's *proven patterns* (Tauri shell, Rust service in-binary, process-isolated engines, pinned/resumable model manager, quantized model sets by VRAM tier, full-provenance takes).
- Reuse its *MIT code only where it is separable and attributed* (score reader/writer concepts, MIDI editor `signal` is MIT upstream) — behind our own interfaces. (Mastering design no longer applies here — mastering is DAW-side now; see §1.4.)
- Build our differentiation — **Commercial-Safe Mode (a provenance and licence-status system), Artist Sound Profiles, and a first-class handoff to Loso DAW** — as original LosoMedia code.
- Make **ACE-Step 1.5 the default launch engine, not YuE2** — *subject to the per-artifact licence verification in §4. ACE-Step's status is UNVERIFIED until that gate passes; this proposal does not clear it.* YuE2 ships as an opt-in, clearly-labelled, non-commercial-for-companies engine.

**Product boundary (per merged PR #6 and Loso's 2026-12-07 decisions):** Loso Studio and Loso DAW are two separate standalone products until both are fully built. Studio is the AI-generation side. The DAW is the hand-editable recording, arranging, editing, stem separation, mixing, mastering, and bouncing side, on a JUCE/Tracktion engine with Tauri/Rust/React as its supporting layer. Nothing in this proposal builds DAW capabilities into Studio; where the two meet, they meet through the handoff contract in §1.4.

That is my main disagreement with the obvious plan ("clone the YuE2 experience, swap the logo"): the product's centre of gravity must be licensing + workflow, not model quality. YuE2 wins on raw song quality today. We should not compete head-on there in v1.

---

## 1. Recommended architecture

### 1.1 Shape: three layers, hard boundaries

```
┌─────────────────────────────────────────────────────────────┐
│ UI  React 19 + TypeScript + Vite (WebView2)                  │
│     No direct filesystem, no direct process, no secrets.     │
│     Talks ONLY to the Rust core via Tauri commands/events.   │
├─────────────────────────────────────────────────────────────┤
│ CORE  Rust (Tauri 2) — `loso-core`                           │
│     Project DB (SQLite), library, job queue, GPU arbiter,    │
│     model manager, license registry, handoff exporter,       │
│     preview player (audition only), updater, MCP (later).    │
│     Owns ALL state. Supervises every worker.                 │
├─────────────────────────────────────────────────────────────┤
│ WORKERS  One process per engine — crash-isolated sidecars    │
│     Native (GGUF/C++):  yue-server, llama.cpp                │
│     Python (frozen):    ace-step, rvc, training      │
│     Protocol: JSON-RPC 2.0 over Windows named pipe,          │
│     per-worker random token, job_id + progress + cancel.     │
│     Process isolation is a stability boundary, NOT a         │
│     security sandbox — see §7 before claiming otherwise.     │
└─────────────────────────────────────────────────────────────┘
```

Why this, specifically:

1. **Rust core, not Python core.** YuE2-Studio's best decision is "no Python in the shipping path" — its service is compiled into the binary, it supervises the engine, restarts it on model-set switch, and imports finished songs itself so a result is never lost if the window reloads mid-generation. Copy that behaviour. Python packaging on Windows (PyInstaller + CUDA torch) is the #1 source of "works on my machine" failures in this category.
2. **But do not follow YuE2 into "no Python, ever."** That is its hidden weakness. Most of the ecosystem we need — ACE-Step, Demucs, RVC training, most LoRA trainers — is Python-native. YuE2 can avoid Python because it leans on hand-ported C++ (yue2.cpp, audio.cpp, HOT-Step). We do not have those ports for ACE-Step. Forcing everything native would delay us by months per engine. Compromise: **Python is allowed, but only inside frozen, versioned, crash-isolated worker processes that the Rust core can kill and restart.** The user never installs Python. The core never imports Python.
3. **No DAW audio engine in Studio.** Studio's only audio output is a **preview player**: single-stream decode and playback of a take or stem for auditioning (play/pause/seek, A/B take compare), implemented in Rust (`cpal` + `symphonia` decode) so WebView audio limits don't apply. It is explicitly **not** a multitrack mixer, has no routing, no plugin hosting, no latency compensation, no automation, and no mastering chain — those are Loso DAW capabilities (JUCE/Tracktion) and building them here would recreate the hybrid product PR #6 ruled out. The UI sends control messages; it never touches samples.
4. **Everything is a job.** Generation, conversion, training, handoff export — all go through one durable job queue in SQLite with states `queued → running → succeeded/failed/cancelled`, progress events, and artifact records. If the app closes mid-job, on relaunch the job is marked interrupted and its partial artifacts are preserved. YuE2 does this for songs; we do it for *everything*.

### 1.2 Data model (SQLite, local-first)

Core tables: `projects`, `takes` (every generation is an immutable take, never overwritten), `assets` (audio/midi/stems, content-hash addressed), `prompts` (style/lyrics/seed/engine/model-set — the reproducibility record), `sound_profiles`, `models`, `licenses`, `jobs`, `plugins`.

Project on disk = a folder the user owns:
```
My Song/
  project.loso.json      # manifest, human-readable, git-friendly
  audio/  midi/  stems/  lyrics/  handoffs/
```
Plain files, no lock-in — deliberately copying YuE2's "plain files, tags written into each file" strength. SQLite is an index/cache over the folders, rebuildable by rescan. If our DB dies, the user's music does not.

### 1.3 Reproducibility / provenance (non-negotiable)

Every take stores: engine id + version, model file SHA-256s, quantisation, seed, full prompt, lyrics, sound-profile id + version, parent take id, **plus the execution context: OS, hardware/backend (GPU model, driver, CUDA/Vulkan/runtime versions), library versions, and a per-engine determinism status.**

**What we promise is reproducible configuration and provenance — not bit-identical output.** GPU kernels, driver/runtime versions, and nondeterministic operations can change the rendered audio even with identical seed and weights. Re-rendering replays the recorded configuration and will usually produce the same or a near-identical result; where an engine/backend is verified deterministic, the registry records that per engine + backend, and only then may the UI say so. **The original generated artifact is the authoritative take** — it is stored, hashed, and never overwritten, so nothing about a take's identity depends on re-rendering.

Provenance is also our licence-status evidence: it records what made a track and the licence status of the models involved. It does **not** prove a finished song is legally cleared for commercial release — user-imported samples, lyrics, reference tracks, and datasets carry rights that model metadata cannot verify (see §8.3).

### 1.4 The DAW handoff contract (new in this revision)

Studio's output boundary is a **versioned handoff bundle** (`loso-handoff/1`) that Loso DAW imports. Studio never writes into the DAW's internal project format, and the DAW never reaches into Studio's DB — the bundle is the whole contract, so either side can evolve behind it and the contract can be versioned independently of both apps.

A handoff bundle contains:
- `handoff.json` — contract version, source project id/name, creation timestamp, Studio version.
- **Takes** selected for handoff: audio files (WAV/FLAC) with their full provenance records (§1.3) and per-take licence-status entries from the registry.
- **No stems from Studio.** Stem separation is DAW-side (Loso's 2026-12-08 ruling): Studio hands off un-separated takes, and the DAW runs separation on import, recording the separation engine + model provenance in its own project.
- **Lyrics** (plain text + section markers) and **MIDI/score** files where the generating engine produced them.
- **Sound Profile reference** (id + version + a human-readable summary) so the DAW side can display the artist context without owning the profile system.
- **Rights declarations**: for every user-supplied asset in the bundle (imported samples, reference tracks, user lyrics), the user's recorded rights declaration travels with it, explicitly marked *user-declared, not verified by LosoMedia*.

The DAW's obligations under the contract: import takes/stems as tracks/clips with provenance viewable, preserve the licence-status badges (an NC-badged take must not silently become a clean track), and treat the bundle as read-only source material (its own project is a new artifact). A future shared project format (PR #6's shared-foundations idea) may supersede the bundle; until Loso decides that, the bundle is the integration. Stem separation and *mixing*, recording, arranging, editing, mastering, and release export are DAW roadmap items — they appear in this proposal only as the handoff's receiving end.

---

## 2. Proposed folder structure

```
loso-studio/
  apps/
    desktop/                  # Tauri 2 app
      src-tauri/              # Rust shell: window, updater, sidecar supervisor
      src/                    # React UI
        features/
          create/  lyrics/  profiles/  voice/  train/
          library/ handoff/ settings/
        components/  stores/  api/   # api/ = typed Tauri command wrappers only
  crates/
    loso-core/                # domain logic, job queue, project model
    loso-db/                  # SQLite (rusqlite, migrations)
    loso-preview/             # audition player ONLY: decode + single-stream playback (cpal/symphonia) — not a mixer, not an engine
    loso-models/              # model manager: catalogue, download, verify, tiers
    loso-licenses/            # license registry + Commercial-Safe policy engine
    loso-gpu/                 # device probe, VRAM budgeting, worker leases
    loso-worker-proto/        # JSON-RPC protocol types shared by all workers
    loso-handoff/             # loso-handoff/1 bundle writer + validator
    loso-mcp/                 # (Milestone 5+) MCP server, scoped tools
  workers/
    worker-ace-step/          # Python 3.11, frozen with PyInstaller
    worker-rvc/               # Python, RVC inference + training
    worker-train/             # Python, LoRA training (ACE-Step first)
    worker-yue2/              # Native: bundles yue-server (yue2.cpp, MIT)
    worker-assistant/         # Native: llama.cpp + small local LLM
  engines/                    # Engine manifests ONLY — no code, no weights
    ace-step.engine.json
    yue2.engine.json
    rvc.engine.json
    ...
  models-catalogue/
    catalogue.json            # pinned revisions + SHA-256 + size + licence id
  licenses/
    REGISTRY.json             # every code + weights licence, machine-readable
    third-party/              # full licence texts, shipped in the installer
  distribution/
    nsis/  signing/  updater/ # Tauri bundler config, latest.json feed
  docs/
    ARCHITECTURE.md  LICENSING.md  ENGINE_AUTHORING.md  GPU_POLICY.md  HANDOFF.md
  scripts/
    build-worker.ps1  build-release.ps1  verify-licenses.ps1  sbom.ps1
```

Rules: UI never imports a worker; workers never touch the DB; only `loso-core` writes state. Engines are data (manifests), not code branches — adding an engine must not require a UI release. Removed in this revision: `loso-audio` (mixer graph / loudness) and `loso-export` (mastering/release pipeline) — both are Loso DAW scope now. Single-asset file export (save a take as WAV/FLAC/MP3 with tags) stays in `loso-core`; it is not DAW-grade export.

---

## 3. Reuse / rewrite / reject — reference project audit

### Reuse (MIT code / patterns, with attribution, after a file-level licence check)
| Item | How |
|---|---|
| Tauri + Rust/Axum-in-binary service pattern | Re-implement the pattern; optionally reuse separable MIT modules after audit |
| Quantised model-set tiers by VRAM (BF16 9.9 GB @ ≥12 GB, Q8_0 5.1 GB @ ≥8 GB, Q6_K 4.3 GB @ ≥7 GB, Q5_K_M 4.0 GB @ ≥5.5 GB) | Copy the *tiering idea* and UX (auto-preselect, user confirms download). The figures are YuE2's published numbers for *its* models — hypotheses for ours until benchmarked (§5) |
| Pinned HF revisions + SHA-256 + resumable downloads + "drop the file in by hand and it's recognised" | Re-implement in `loso-models`; this UX is excellent |
| Score ↔ MIDI conversion approach (ported upstream from YuE2-ComfyUI, Apache-2.0) | Port from the Apache-2.0 upstream, not from YuE2-Studio, to keep the chain clean. (Score *display* in Studio; editing depth is DAW-side) |
| MIDI editor | Use upstream `signal` (MIT) directly, our own fork — for score/lyric-timing views in Studio; full MIDI editing is a DAW feature |
| MCP-for-agents concept | Defer to M5+, scope it down hard (see §11.6) |

### Rewrite (ours, original)
Project/take library, lyrics & prompt workspace, Sound Profiles, GPU arbiter, license registry + Commercial-Safe Mode, model manager UI, preview player, handoff exporter, installer branding, updater feed, telemetry (opt-in, off by default — YuE2 defaults its anonymous stats checkbox *on*; we will not). *(Mixer, mastering, and the release pipeline were listed here in revision 1 — they are Loso DAW scope now, not Studio rewrites.)*

### Reject / do not inherit
- **Winamp mode, MilkDrop visualiser, DJ decks, songbook, karaoke video, built-in player-as-a-product.** Fun, and exactly the scope creep that makes YuE2-Studio unmaintainable for a small team. A simple A/B take-compare preview player is in scope; a media player is not.
- **AGPL-3.0 audioMotion-analyzer** — LosoMedia policy: do not ship AGPL components in the closed commercial product until counsel reviews the specific integration (AGPL's obligations turn on how a component is integrated and distributed; the policy is "not until reviewed," not a claim that AGPL can never be used commercially). Use an MIT spectrum analyser or write one (it's an FFT + canvas).
- **GPL-2.0 A320U SoundFont** — replace with a CC0/MIT-licensed GM soundfont (same policy reasoning: per-artifact obligations recorded in the registry, default is do-not-ship until reviewed).
- **CC BY-NC-SA community model merges in the default catalogue** — NC + ShareAlike terms make them policy-flagged: they may exist as user-installed content with the licence shown, never as a Loso-shipped/recommended download.
- **Bundling CUDA cuBLAS DLLs.** YuE2 downloads `cublas64_13.dll`/`cublasLt64_13.dll` (~391 MB zip) on first NVIDIA start because NVIDIA's licence does not allow bundling them. We must do the same — do not "fix" this by shipping them.
- **Telemetry on by default, news feed from our server every hour.** Trust cost > value for a paid artist tool.

---

## 4. AI engines to support

Licence status below must be re-verified against the exact model card / repo at integration time and recorded in `licenses/REGISTRY.json` — licences in this space change (YuE's changed when YuE2 replaced it). **No engine is enabled in Commercial-Safe Mode on this document's say-so: per-artifact registry verification is the gate for every engine, and the default engine below is explicitly UNVERIFIED until that gate passes.**

### Tier 1 — ship in prototype / v1
| Engine | Job | Licence posture | Runtime |
|---|---|---|---|
| **ACE-Step 1.5** (Turbo + SFT + Base DiTs) | Default song generation: text→song w/ vocals, cover, repaint, extract, complete | **UNVERIFIED — NOT CLEARED FOR COMMERCIAL-SAFE MODE.** Earlier drafts of this proposal asserted "Commercial-Safe: YES" from the project's general Apache-2.0/MIT posture before the exact 1.5 artifacts were pinned; that assertion is withdrawn. See the per-artifact pin table below — every field must be filled from the artifact's own licence text and the row marked verified before this engine ships as the default or appears in Commercial-Safe Mode | Python worker, torch, ~6 GB VRAM (hypothesis — §5) |
| **YuE2** (yue2.cpp, GGUF tiers) | Score-first generation: editable score → song, covers via SheetSage2 | Code MIT; **weights CC BY-NC 4.0 + individual-creator permission; companies need a licence** → **Commercial-Safe: NO (gated)** | Native worker |
| **HTDemucs** (6-stem) | Stem separation — **DAW-side since Revision 2.1 (Loso's 2026-12-08 ruling)**, not a Studio engine. Studio hands off un-separated takes; the DAW runs separation on import and records its provenance there. Listed here only so the boundary is explicit | — (DAW engine table) | — |
| **RVC** | Voice conversion on vocal stems (separation itself is DAW-side; stems arrive from the DAW or as user-supplied files) | MIT code → YES for the tool, *after registry verification*; voice *rights* are governed by the consent regime in §8.5 — a consent record is required per profile, and an attestation is a record, not proof of rights | Python worker |
| **faster-whisper / Whisper** | Lyric transcription, lyric timing | MIT / Apache-2.0 → YES, *after registry verification* | Python or native (whisper.cpp) |
| **llama.cpp + small instruct LLM** (e.g. Gemma / Qwen class — pick by licence at build time) | Lyrics/style writing assistant, style-by-ear tagging | Varies by model — Qwen Apache-2.0 is the safer default | Native worker |

**Per-artifact pin table — ACE-Step 1.5 (all rows UNVERIFIED as of 2026-12-07):**

**Loso's decision (2026-12-08): ACE-Step remains the default engine, and it ships only if verification clears** — every row below verified per the rule, including resolving the Qwen-lineage question found by the 2026-12-08 verification note (no LICENSE file in any weight repo; the bundled text encoder is byte-identical to Qwen's Apache-2.0 weights re-tagged MIT; the LMs are Qwen3 derivatives). Until then the engine stays UNVERIFIED and hidden in Commercial-Safe Mode.

| Artifact | Canonical source | Exact revision | Filename(s) | Code licence | Weights licence | Restrictions | Licence-text URL/copy | Review date | Status |
|---|---|---|---|---|---|---|---|---|---|
| Turbo DiT weights | TO PIN at verification | TO PIN | TO PIN | TO VERIFY | TO VERIFY | TO RECORD | TO COPY into `licenses/third-party/` | — | **UNVERIFIED** |
| SFT DiT weights | TO PIN at verification | TO PIN | TO PIN | TO VERIFY | TO VERIFY | TO RECORD | TO COPY | — | **UNVERIFIED** |
| Base DiT weights | TO PIN at verification | TO PIN | TO PIN | TO VERIFY | TO VERIFY | TO RECORD | TO COPY | — | **UNVERIFIED** |
| VAE / text-encoder / tokenizer artifacts the 1.5 distribution requires | TO PIN at verification | TO PIN | TO PIN | TO VERIFY | TO VERIFY | TO RECORD | TO COPY | — | **UNVERIFIED** |
| ACE-Step 1.5 code (worker dependency) | TO PIN at verification | TO PIN (commit/tag) | n/a | TO VERIFY | n/a | TO RECORD | TO COPY | — | **UNVERIFIED** |

Rule: a row leaves UNVERIFIED only when every field is filled from the artifact's own repository and licence text (not a model-card summary, not a blog post), the licence text is copied into `licenses/third-party/`, and the registry entry is dated. Until then the engine manifest carries `"commercial_safe": false` and Commercial-Safe Mode hides the engine entirely.

### Tier 2 — after v1, each behind its own licence review
Stable Audio 3 (Stability Community Licence: commercial only under $1M revenue + registration — conditional, needs an in-product revenue/registration notice), Magenta RealTime 2 (weights CC-BY-4.0 — attribution plumbing required), MiniMax Music 3 (custom community licence — do not ship until counsel reads it), Basic Pitch (Apache-2.0, audio→MIDI), Mel-Band RoFormer (check weights licence), Apollo audio restoration.

### Do not ship (as bundled/recommended downloads)
MusicGen / AudioGen weights (CC BY-NC), SongGeneration/LeVo (non-commercial), MuScriptor weights (CC BY-NC 4.0), Seed-VC (GPL-3.0 — policy-flagged for a distributed bundle; permissible only as a clearly separate user-installed item after review), anything NC-SA. **LosoMedia policy: artifacts whose licences carry non-commercial terms, share-alike terms, or copyleft obligations never enter the installer or the default catalogue until the exact obligations for that artifact and integration path are recorded in the registry and reviewed.** That is a conservative shipping policy, not a legal conclusion about what those licences permit in the abstract — obligations differ by licence, artifact, modification, and distribution path, and the registry records them per artifact. Policy-flagged items can only arrive as user-installed content, with the licence shown before download. Process isolation does not change any licence obligation (§7).

---

## 5. GPU resource management

One GPU, many hungry workers — this needs an arbiter, not hope.

**Evidence status (new in this revision):** every number in this section — backend/driver floors, the 768 MB headroom, VRAM tiers, and the performance anchors in the appendix — is a **hypothesis** carried over from the reference project's published figures for *its* models, not a measurement of our workers. Before M2 ships, each engine gets a reproducible benchmark record: exact model revision × worker/runtime version × backend × GPU × driver × quantisation × generation duration × peak VRAM, stored in the catalogue next to the model it describes. **Per-engine measured profiles replace the global assumptions below as they land**; manifests ship with measured values or are labelled estimates in the UI.

1. **Probe at startup** (`loso-gpu`): vendor, model, VRAM total/free, driver version, available backends (CUDA 13 / CUDA 12 / Vulkan / CPU), via NVML for NVIDIA, DXGI + Vulkan query for AMD/Intel. Cache the result; re-probe on worker crash.
2. **Single-lease policy for v1:** only ONE heavy worker holds the GPU at a time. Generation, conversion and training all queue through the arbiter. This sounds limiting; it is actually the correct call — two 6 GB models on a 12 GB card thrash and OOM. YuE2's own numbers suggest why: an 8 GB card already drops to 0.6× realtime on YuE2 alone (hypothesis for our stack, to be benchmarked).
3. **VRAM budgeting:** every engine manifest declares `vram_mb` per model-set/quant. Arbiter admits a job only if `free_vram ≥ declared + headroom` (768 MB headroom is the starting hypothesis; benchmarks may revise it per engine); otherwise it first unloads the resident model (LRU), then queues. Never let torch/CUDA discover OOM by itself — a CUDA OOM often poisons the process; our failure mode is a clean "unload & retry once, then fail the job with a plain-English reason."
4. **Model residency:** last-used generation model stays resident for fast re-takes (the common loop is generate → tweak → regenerate). Idle timeout 10 min → unload. Training takes an *exclusive, non-preemptible* lease and the UI must say so.
5. **Quantisation tiers are a GPU feature, not a settings page:** auto-select BF16 / Q8_0 / Q6_K / Q5_K_M by detected VRAM (table in §3), show the size/quality trade in one line, let the user override per engine.
6. **Backend fallback chain:** CUDA 13 (driver ≥580, Turing+) → CUDA 12 → Vulkan (AMD/Intel, labelled Experimental) → CPU (labelled with an honest time estimate, e.g. "~2.5 hrs for a 3-min song on CPU" class messaging, not a spinner and a lie). Driver floors and fallback behaviour are hypotheses until the benchmark pass verifies them per backend.
7. **CPU jobs are separate:** tempo detection, tagging, transcription — run on CPU concurrently with GPU work, capped at n−1 threads so the UI stays responsive.

---

## 6. Model downloads & installation

Copy YuE2's proven mechanics, add the licence gate it lacks:

- **Catalogue as data:** `models-catalogue/catalogue.json` — per file: engine, role, URL (HF), pinned revision, SHA-256, size, licence id, VRAM tier. Shipped with the app; updatable from a signed JSON feed so we can fix a broken pin without an app release.
- **Download manager (Rust):** resumable (HTTP Range), parallel chunks (4), verify SHA-256 before the file becomes visible to any worker, atomic rename from `.part`, shared cache across engines (the YuE2 VAE is used by generation *and* training — download once).
- **Storage:** user-chosen library root, default `%LOCALAPPDATA%\LosoStudio\models\`, portable mode = beside the exe. "Move models to another drive" is a v1 settings button, not a post-launch apology — model sets are 4–20 GB each and will fill a C: drive.
- **Licence gate before download:** every model card shows its licence in plain English + a `Commercial use: Yes / No / Conditional / Unverified` badge from the registry. NC models require an explicit acknowledgement click, recorded locally. In **Commercial-Safe Mode** (a global toggle, ON by default for new installs) NC/conditional/**unverified** engines are hidden entirely — not greyed, hidden — and existing NC takes are badged in the library and excluded from handoff bundles marked release-bound. **ACE-Step 1.5 stays hidden in Commercial-Safe Mode until its §4 pin table is fully verified.**
- **No weights in the installer, ever.** Installer stays small; first-run wizard probes GPU → preselects sets → user confirms → downloads. Offline/manual install: dropping a file with the exact catalogue name into the right folder is recognised and hash-checked, exactly as YuE2 does.
- **LoRAs / user models:** imported by hash + manifest, licence field is user-declared and defaults to "unknown — treated as non-commercial until you say otherwise."

---

## 7. Modular plugin / engine system

Do not build a general plugin marketplace in v1. Build an **engine system** with a plugin-shaped contract:

**Manifest (`*.engine.json`)** — the whole contract:
```json
{
  "id": "ace-step-1.5",
  "version": "1.5.0",
  "display_name": "ACE-Step 1.5",
  "capabilities": ["generate_song", "cover", "repaint", "extract"],
  "runtime": { "type": "python-worker", "entry": "worker-ace-step.exe",
               "protocol": "loso-worker/1" },
  "models": [{ "role": "dit-turbo", "catalogue_ref": "ace15/turbo", "vram_mb": 6144 }],
  "license": { "code": "Apache-2.0", "weights": "see-registry", "commercial_safe": false },
  "inputs":  { "style": "text", "lyrics": "text", "duration_s": "int", "seed": "int" },
  "outputs": { "audio": "asset", "provenance": "record" }
}
```
(`"commercial_safe": false` is the honest default for the default engine until §4 verification completes; the registry, not the manifest, is the authority — the manifest value is a cache that CI checks against the registry.)

**Worker protocol (`loso-worker/1`):** JSON-RPC 2.0 over a Windows named pipe (`\\.\pipe\loso-<worker>-<pid>`). The core creates the pipe with an ACL restricted to the current user's SID, spawns the worker, and passes the per-launch random token to the worker over a one-time inherited handle at spawn — the token is never written to disk, never in the manifest, and dies with the process; the worker's first pipe message must present it. (A named pipe is reachable by other processes running as the same user if they can guess the name and the ACL allows it — the ACL + unguessable token + short lifetime are defence in depth for *our own* workers, not a general sandbox; see Trust tiers.) Methods: `health`, `load_model`, `unload_model`, `run_job` (streaming `progress` notifications), `cancel_job`, `shutdown`. Audio passes by **file path in the content-addressed asset store, never base64 over the pipe.** Workers are supervised: heartbeat 5 s, kill + restart on hang, max 2 restarts then the job fails with the worker's last log lines attached to the error.

**Trust tiers — with the security model stated honestly:**
- **Process isolation is a crash/stability boundary, not a security sandbox.** A separate process running as the same Windows user can ordinarily read that user's files and reach the network, whatever its manifest declares. A manifest field like `network: true` is a *declaration we display*, not an enforceable boundary. Nothing in this proposal may claim a worker is "sandboxed" until the isolation below is implemented and tested.
- (1) *Bundled* — signed by LosoMedia, full capabilities. These are our own processes; the token/pipe protocol protects the control channel, and their trust comes from our signature, not from isolation.
- (2) *Catalogue* — third-party engines we reviewed; manifest + worker hash pinned in our signed catalogue feed, binaries signed or hash-pinned before first run. Review is a code-review act by LosoMedia, recorded in the registry — again, trust by vetting, not by sandbox.
- (3) *User-installed executable workers* — **DEFERRED from v1.** Revision 1 allowed any folder with a manifest to run as a worker with an "unverified" badge; a badge is not a boundary, so this tier does not ship until enforceable Windows isolation exists: restricted token or AppContainer (or equivalent) for the worker process, explicit filesystem grants limited to the asset store and its own model dir, network enforcement (deny by default, allowlist enforced by the platform, not the manifest), named-pipe ACLs, job-object limits on child processes and memory, and a clear warning/consent flow that says in plain English what the worker can and cannot touch. User-installed *data* (models, LoRAs, manifests pointing at bundled/catalogue runtimes) remains allowed in v1 — it is executable code that is deferred, not content.
- No in-process DLL plugins for third parties. VST3 hosting is Loso DAW scope (its own host process there), not a Studio feature.

**Versioning:** protocol is semver'd; core refuses a worker whose major protocol version it doesn't speak, with a human-readable message. Manifests are validated against a JSON Schema in CI — a malformed community engine must fail at publish time, not on a user's machine.

---

## 8. Making it commercially distributable

1. **Licence registry is code, not a wiki page.** `licenses/REGISTRY.json` lists every code library, model, font, soundfont and sample we ship or recommend, with SPDX id, source URL, commercial status, **and the exact obligations recorded for that artifact and integration path** (attribution, notice, source-offer, revenue cap, registration — whatever the licence actually imposes). `scripts/verify-licenses.ps1` runs in CI and **fails the release build** if any bundled item is policy-flagged (NC / SA / copyleft classes) **or missing from the registry or marked UNVERIFIED**. That gate enforces *LosoMedia's shipping policy*; it is not a legal determination about any licence. Generate the SBOM (CycloneDX) and the in-app Third-Party Notices screen from the same file — one source of truth.
2. **Ship no weights.** We distribute code + a catalogue. Weights download from their own publishers (HF) under their own licences, after the user sees the licence. This keeps us a tool vendor, not a weights redistributor — the distinction that matters for YuE2/SheetSage2.
3. **Commercial-Safe Mode** (§6) is the headline commercial feature — **and its claims are scoped honestly:** it produces a **model/software provenance and licence-status report** for a set of takes: which engines and models made each take, each model's registry licence status, and which parts of the chain are verified, conditional, or unknown. It is **not a legal clearance certificate for a finished song.** User-imported samples, lyrics, reference tracks, voice profiles, LoRAs, and user datasets carry rights that provenance cannot verify; those are tracked as *user-declared* rights, flagged in the report when incomplete or unknown, and the report states plainly what was and was not verified. Export a `RELEASE-LICENSE-REPORT.pdf/md` per release-bound handoff. **No public "commercially cleared" marketing claims until Loso and counsel review the exact wording.**
4. **YuE2 for LosoMedia itself:** if LosoMedia (the company) wants to *use* YuE2 weights commercially — e.g. generating catalogue music — that needs a licence from M-A-P per their MODEL_LICENSE. Shipping the gated downloader to individual creators is a different act from the company using the weights. Flag for counsel before any LosoMedia commercial release made with YuE2. (ACE-Step output carries no such known issue *if and when* its §4 verification confirms the permissive posture — until then this sentence is a hypothesis too.)
5. **Voice rights — a consent regime, not a checkbox.** Revision 1 called voice rights "the user's problem" with an attestation; that language is withdrawn. For every voice profile: (a) an **authorization record** — who is authorizing, whose voice it is, the permitted uses (conversion of the user's own recordings, commercial release, etc.), and the date; (b) **consent records** stored with the profile, where the rights holder is anyone other than the user; (c) **revocation**: a rights holder (or the user) can revoke, which deletes the profile and flags derived takes for deletion; (d) **abuse reporting**: a channel for a person who believes their voice was profiled without consent, with takedown of the profile as the default response while it is reviewed; (e) **restrictions**: no profiles of third-party/public identities without documented authorization, and no celebrity-voice catalogue, ever. An attestation is a *record of what the user declared*, timestamped and stored — the UI and the licence-status report must never present it as LosoMedia having verified the underlying rights.
6. **Windows distribution mechanics:** Tauri NSIS installer, Tauri updater with signed `latest.json` (minisign key in CI secrets, never in repo), **EV code-signing certificate for LosoMedia** (OV certs no longer fully clear SmartScreen reputation — budget for EV or accept weeks of SmartScreen warnings), WebView2 evergreen bootstrapper, VC++ runtime shipped app-local. No hardcoded keys anywhere: updater pubkey is public-by-design; any future API keys go in Windows Credential Manager via the worker that needs them, entered by the user in Settings.
7. **Privacy as a feature:** local-first, telemetry OFF by default (opt-in, with a "show me exactly what would be sent" viewer), no account required to use the app. Accounts, if ever, are for an optional cloud tier only.

---

## 9. First working prototype (scope-locked)

**Prototype = one vertical slice, done properly:**
ACE-Step generation → take lands in library with full provenance → take packaged as a `loso-handoff/1` bundle that validates against the contract schema (§1.4). Plus: GPU probe + model manager downloading ACE-Step with hash verification, and the job queue surviving an app restart. (Stem separation is DAW-side per Revision 2.1 and is not in this slice.)

Revision 1's slice ended in a stem mixer and loudness export inside Studio; both are DAW scope now, so the slice ends at the handoff — which is the honest test of the two-product split: if a generated song can't cross into the DAW cleanly, the boundary is wrong and we learn it in the prototype, not after M3. A DAW-side import smoke test (the bundle opens in a minimal JUCE/Tracktion host or a contract validator if the DAW isn't standing yet) is the exit check. Single-asset export (save a take as WAV/FLAC/MP3 with tags) is in the slice; it is not DAW-grade export.

Explicitly NOT in the prototype: YuE2, RVC, training, MIDI editor, mixer/mastering, VST, MCP, accounts, cloud, user-installed executable workers. If the slice feels good, we have a product. If it doesn't, no amount of YuE2 score-editing would have saved it.

Hardware floor for prototype testing: RTX 3060 12 GB (our reference "typical artist" machine), RTX 4060 8 GB (quantised/low-VRAM path), one AMD card for the Vulkan smoke test.

---

## 10. First five milestones

| # | Milestone | Exit criteria |
|---|---|---|
| **M1** | **Skeleton + trust layer** (wks 1–3) | Tauri app boots; SQLite + project folders; licence registry + CI licence gate running (UNVERIFIED items fail the gate); GPU probe reports correctly on NVIDIA/AMD/CPU machines; benchmark harness exists and records per-engine profiles in the catalogue format (§5); model manager downloads, resumes, and SHA-256-verifies a test model. No generation yet. |
| **M2** | **Generation slice** (wks 4–7) | ACE-Step Python worker behind the named-pipe protocol (status gated on §4 verification for Commercial-Safe Mode; generation itself may proceed in normal mode with the UNVERIFIED badge shown); GPU arbiter with single-lease + unload; generate → immutable take + provenance in library; A/B take preview player; job survives app restart. **= the prototype in §9 minus handoff.** |
| **M3** | **Cross the bridge** (wks 8–11) | `loso-handoff/1` bundle writer + validator; DAW-side import smoke test passes; lyrics workspace with section templates + local-LLM assistant worker; licence-status report exported with release-bound handoffs. *(Stem separation, mixing, mastering, and release export are Loso DAW milestones, not Studio M3.)* |
| **M4** | **Artist identity** (wks 12–16) | Sound Profiles (style fingerprint: prompt pack + reference tracks + preferred engine settings, versioned); YuE2 native worker as a gated, badged non-commercial engine with score view (ABC + piano-roll display) and re-render; RVC worker under the §8.5 consent regime. *(Score/MIDI editing depth and the piano-roll voice layer are DAW-side per PR #6 and Loso's deferred Q4.)* |
| **M5** | **Train + ship** (wks 17–22) | ACE-Step LoRA training worker (exclusive GPU lease, dataset prep from a folder of songs: transcription + style tagging automated); NSIS installer, EV signing, signed auto-update, SBOM + notices in-app; closed beta to 10 artists incl. a full Tape Deck / Loungin With Loso workflow test. |

MCP/agent access, user-installed executable workers (gated on the §7 isolation spec), and a plugin catalogue feed are **post-M5**. VST3 hosting and MIDI editing depth belong to the DAW roadmap entirely.

---

## 11. How Loso Studio beats its inspiration

1. **Commercial-Safe Mode + a licence-status report per release-bound handoff.** YuE2-Studio cannot tell an artist anything structured about the licence position of what they made. We can, per take, in writing: engines, models, registry status, and an honest statement of what is verified and what is user-declared. That is a provenance and licence-status report — not a legal clearance certificate (§8.3) — and for working independent artists it is still the whole ballgame.
2. **Artist Sound Profiles as a first-class object.** Not a LoRA file in a folder — a versioned profile combining prompt language, reference tracks, engine + settings, voice profile and LoRAs, portable between songs and exportable. "Make it sound like *me*" in one click, across engines. YuE2 has LoRA catalogues; it has no artist identity layer.
3. **One library across engines, with honest badges.** YuE2 pioneered the multi-engine library; we add per-take licence badges (including UNVERIFIED), cost/time stats per engine, and "re-render this take on a commercial-safe engine" as a one-click migration path from a YuE2 take to an ACE-Step take (available once ACE-Step's verification lands).
4. **A handoff, not a dead end.** Studio ends at a versioned bundle the DAW opens natively — takes, lyrics, provenance, and licence status intact — and the DAW separates stems on its side of the bridge — instead of pretending to be the whole studio. The release pipeline (loudness per platform, tags, ISRC fields, cover art, DistroKid-ready folder) is built once, in the DAW, on top of mastered audio — with Studio's licence-status report travelling in the bundle so the release keeps its paper trail.
5. **LosoMedia ecosystem hooks YuE2 can never have:** send a take straight to a Tape Deck collab/review queue on losojones.art, and a "Loungin With Loso" live-review export (clean intro-tagged MP3 + lyric card). Optional, local-first by default, but it's a moat made of community, not code.
6. **Scoped agent access.** YuE2 exposes 162 MCP tools — powerful and a huge support/security surface. We ship ~20 scoped tools (generate, hand off, library read) behind the same token-auth as workers, in M5+. Agents are a feature, not the architecture.
7. **Restraint.** No Winamp skins. Every screen answers "make the song, hand it off, ship the song" — with the middle step belonging to the DAW by design.

---

## 12. Major technical risks

| Risk | Severity | Mitigation |
|---|---|---|
| **Licence contamination** — a policy-flagged artifact (NC / SA / copyleft classes) entering the shipped bundle against LosoMedia policy (YuE2 itself carries AGPL + GPL + NC-SA items) | **Critical** | Registry + CI gate (§8.1); no weights shipped; per-artifact verification at integration, not from blog summaries; obligations recorded per artifact (§4, §8.1) |
| **Default engine unverified** — ACE-Step 1.5's exact artifact terms unconfirmed while it is the proposed default | **Critical** | §4 pin table: UNVERIFIED until every artifact is pinned and its licence text recorded; engine hidden in Commercial-Safe Mode until then; YuE2-gated fallback posture if verification fails |
| **YuE2 company-use trap** — LosoMedia using YuE2 weights commercially without an M-A-P licence | **Critical** | ACE-Step is default (once verified); YuE2 gated + badged; counsel review before any company use (§8.4) |
| **Python worker packaging** — torch/CUDA version matrix, PyInstaller false-positive AV flags, 3–5 GB worker downloads | High | One torch version pinned across all Python workers; workers download on demand like models; sign worker exes; CPU-fallback builds for heavy workers |
| **GPU fragmentation** — CUDA 12 vs 13, driver floors, AMD Vulkan silence/crash bugs (YuE2 hit exactly this on Radeon iGPUs) | High | Backend fallback chain + per-backend smoke test on first run; "Experimental" labelling is honest, not decorative; benchmark programme (§5) replaces assumptions with measurements |
| **Product-boundary drift** — Studio quietly regrowing a mixer/mastering/DAW features and recreating the hybrid PR #6 ruled out | High | §1.4 handoff contract is the only crossing point; preview player scope is explicit (§1.1.3); boundary changes require Loso's decision, recorded in the decision log |
| **Worker security overclaim** — treating process isolation as a sandbox for third-party code | High | §7: isolation ≠ sandbox; user-installed executable workers deferred until AppContainer-class isolation is implemented and tested |
| **Scope creep toward YuE2 parity** — it has 55 releases of features; chasing them kills the schedule | High | §9 scope lock; parity is explicitly not a goal |
| **HF as single point of failure** — pinned revisions can be gated, moved, or rate-limited | Medium | Signed catalogue feed allows mirror URLs per file; manual drop-in install path; cache verification by hash, not by source |
| **Voice-cloning abuse / takedowns** | Medium | §8.5 consent regime: authorization + consent records, revocation/deletion, abuse reporting, no third-party identity profiles without documented authorization |
| **SmartScreen / signing reputation** | Medium | EV cert from day one of public builds; consistent publisher identity |
| **Training data rights for LoRAs** — users training on uncleared catalogues | Medium | Dataset manifest requires a rights declaration; profiles default to private/local; declarations are recorded as user-declared, not verified (§8.3) |
| **Three-agent coordination overhead** — parallel proposals diverging | Low | This document is a proposal for Loso's decision; disagreements are stated, not smoothed over, per the collaboration directive |

---

## Appendix — key facts relied on (checked 2026-12-06)
- YuE2-Studio: MIT code; Tauri/React UI; Rust/Axum service in-binary at 127.0.0.1:8791; yue-server (yue2.cpp, C++/CUDA, GGUF) at 127.0.0.1:18087; separate trainer + VST host processes; NSIS installer + signed updater; 162 MCP tools.
- YuE2 model sets: BF16 9.9 GB (≥12 GB VRAM), Q8_0 5.1 GB (≥8 GB), Q6_K 4.3 GB (≥7 GB), Q5_K_M 4.0 GB (≥5.5 GB); weights pinned + SHA-256 from Serveurperso/YuE2-GGUF.
- YuE2-3B/VAE weights: CC BY-NC 4.0 + individual-creator monetisation permission (MODEL_LICENSE, 2026-09-16); companies need a licence. SheetSage2 + decoder companion: CC BY-NC 4.0, no carve-out. Bundled audioMotion-analyzer: AGPL-3.0. A320U SoundFont: GPL-2.0. MIDI editor `signal`: MIT. Score/MIDI port source YuE2-ComfyUI: Apache-2.0.
- Performance anchors (YuE2, 3-min song): RTX-class 24 GB ≈ 1 min; 12 GB ≈ 2 min; ≤8 GB ≈ 5 min; CPU ≈ 2.5 hrs. LoRA training: NVIDIA RTX 30+, ≥11 GB VRAM. **These are the reference project's published figures for its own models — hypotheses for Loso Studio, not measurements (§5).**
- ACE-Step 1.5: **UNVERIFIED** — exact artifacts, revisions, and licence texts to be pinned per §4 before any commercial-safe claim. Demucs / RVC / Whisper licence postures per §4 — **each to be re-verified against its exact artifacts before integration and recorded in the registry; no engine enters Commercial-Safe Mode unverified.**
