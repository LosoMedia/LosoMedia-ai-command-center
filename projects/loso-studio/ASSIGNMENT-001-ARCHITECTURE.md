# LOSO STUDIO — DEVELOPMENT TEAM ASSIGNMENT 001
## Architecture Proposal — Muse / Valen (independent review)
Date: 2026-12-06 · Status: Proposal for Loso's decision · Reference: github.com/timoncool/YuE2-Studio (main, commit b698b11, checked 2026-12-06)

---

## 0. Verdict up front

Do **not** fork YuE2-Studio and rebrand it. Do **not** try to out-feature it in v1.

YuE2-Studio is MIT-licensed code, 4,011 commits, 55 releases, and already ships: Tauri + React UI, a Rust/Axum service compiled into the desktop binary on 127.0.0.1:8791, a native C++/CUDA `yue-server` (yue2.cpp / GGUF), a separate LoRA trainer process, a separate VST3 host process, an NSIS installer + signed auto-updater, resumable SHA-256-pinned model downloads, and a 162-tool MCP server. That is 12+ months of solo-dev momentum we will not beat by rewriting it in Rust+Python from scratch.

What we *can* beat it on is the thing it is structurally bad at: **commercial legality and artist workflow.**

Its headline model is commercially radioactive for a company. The studio code is MIT, but YuE2-3B / YuE2 VAE weights are CC BY-NC 4.0 with a narrow individual-creator permission — "Companies that want to use the weights commercially need a license from their authors." SheetSage2 and the Mothersuperior decoder companion are CC BY-NC 4.0 *without* that carve-out. Its catalogue also mixes in CC BY-NC-SA 4.0 community merges, a GPL-2.0 SoundFont, and an AGPL-3.0 visualiser component (audioMotion-analyzer). None of that stops an individual creator. All of it stops LosoMedia selling Loso Studio as a clean commercial product if we inherit it blindly.

**Recommendation: Clean-room product, borrowed architecture.**
- Borrow YuE2-Studio's *proven patterns* (Tauri shell, Rust service in-binary, process-isolated engines, pinned/resumable model manager, quantized model sets by VRAM tier, exact-replay provenance).
- Reuse its *MIT code only where it is separable and attributed* (score reader/writer concepts, MIDI editor `signal` is MIT upstream, matchering-style mastering design) — behind our own interfaces.
- Build our differentiation — **Commercial-Safe Mode, Artist Sound Profiles, and a release pipeline for independent artists** — as original LosoMedia code.
- Make **ACE-Step 1.5 the default launch engine, not YuE2**, because ACE-Step is permissively licensed (Apache-2.0 / MIT depending on the 1.5 distribution — verify the exact artifact before shipping) and is currently the only full-song-with-vocals open model that is commercially clean. YuE2 ships as an opt-in, clearly-labelled, non-commercial-for-companies engine.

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
│     model manager, license registry, audio engine (cpal),    │
│     export/mastering pipeline, updater, MCP server (later).  │
│     Owns ALL state. Supervises every worker.                 │
├─────────────────────────────────────────────────────────────┤
│ WORKERS  One process per engine — crash-isolated sidecars    │
│     Native (GGUF/C++):  yue-server, llama.cpp                │
│     Python (frozen):    ace-step, demucs, rvc, training      │
│     Native Rust:        audio-to-midi, mastering DSP         │
│     Protocol: JSON-RPC 2.0 over Windows named pipe,          │
│     per-worker random token, job_id + progress + cancel.     │
└─────────────────────────────────────────────────────────────┘
```

Why this, specifically:

1. **Rust core, not Python core.** YuE2-Studio's best decision is "no Python in the shipping path" — its service is compiled into the binary, it supervises the engine, restarts it on model-set switch, and imports finished songs itself so a result is never lost if the window reloads mid-generation. Copy that behaviour. Python packaging on Windows (PyInstaller + CUDA torch) is the #1 source of "works on my machine" failures in this category.
2. **But do not follow YuE2 into "no Python, ever."** That is its hidden weakness. Most of the ecosystem we need — ACE-Step, Demucs, RVC training, most LoRA trainers — is Python-native. YuE2 can avoid Python because it leans on hand-ported C++ (yue2.cpp, audio.cpp, HOT-Step). We do not have those ports for ACE-Step. Forcing everything native would delay us by months per engine. Compromise: **Python is allowed, but only inside frozen, versioned, crash-isolated worker processes that the Rust core can kill and restart.** The user never installs Python. The core never imports Python.
3. **Audio playback/mixing must NOT live in the WebView.** Web Audio in WebView2 is fine for a player/preview, not for a low-latency multi-stem mixer with VST hosting. Playback, stem mixing, loudness metering and export rendering belong in Rust (`cpal` + `symphonia` decode, own mixer graph). The UI sends control messages; it never touches samples. This is where a naive React-first build will fail first.
4. **Everything is a job.** Generation, separation, conversion, training, export — all go through one durable job queue in SQLite with states `queued → running → succeeded/failed/cancelled`, progress events, and artifact records. If the app closes mid-job, on relaunch the job is marked interrupted and its partial artifacts are preserved. YuE2 does this for songs; we do it for *everything*.

### 1.2 Data model (SQLite, local-first)

Core tables: `projects`, `takes` (every generation is an immutable take, never overwritten), `assets` (audio/midi/stems, content-hash addressed), `prompts` (style/lyrics/seed/engine/model-set — the exact-replay record), `sound_profiles`, `models`, `licenses`, `jobs`, `plugins`.

Project on disk = a folder the user owns:
```
My Song/
  project.loso.json      # manifest, human-readable, git-friendly
  audio/  midi/  stems/  lyrics/  exports/
```
Plain files, no lock-in — deliberately copying YuE2's "plain files, tags written into each file" strength. SQLite is an index/cache over the folders, rebuildable by rescan. If our DB dies, the user's music does not.

### 1.3 Exact replay / provenance (non-negotiable)

Every take stores: engine id + version, model file SHA-256s, quantisation, seed, full prompt, lyrics, sound-profile id + version, and parent take id. Re-render = replay that record. This is YuE2's best product idea ("re-render bit-for-bit, or with a new seed, without composing again") and it is also our legal shield: provenance is how an artist proves what made a track and under what licence.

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
          stems/   editor/  mixer/   library/  settings/
        components/  stores/  api/   # api/ = typed Tauri command wrappers only
  crates/
    loso-core/                # domain logic, job queue, project model
    loso-db/                  # SQLite (rusqlite, migrations)
    loso-audio/               # cpal playback, mixer graph, loudness (EBU R128)
    loso-models/              # model manager: catalogue, download, verify, tiers
    loso-licenses/            # license registry + Commercial-Safe policy engine
    loso-gpu/                 # device probe, VRAM budgeting, worker leases
    loso-worker-proto/        # JSON-RPC protocol types shared by all workers
    loso-export/              # WAV/FLAC/MP3, tagging, release packs
    loso-mcp/                 # (Milestone 5+) MCP server, scoped tools
  workers/
    worker-ace-step/          # Python 3.11, frozen with PyInstaller
    worker-demucs/            # Python, HTDemucs
    worker-rvc/               # Python, RVC inference + training
    worker-train/             # Python, LoRA training (ACE-Step first)
    worker-yue2/              # Native: bundles yue-server (yue2.cpp, MIT)
    worker-assistant/         # Native: llama.cpp + small local LLM
  engines/                    # Engine manifests ONLY — no code, no weights
    ace-step.engine.json
    yue2.engine.json
    demucs.engine.json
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
    ARCHITECTURE.md  LICENSING.md  ENGINE_AUTHORING.md  GPU_POLICY.md
  scripts/
    build-worker.ps1  build-release.ps1  verify-licenses.ps1  sbom.ps1
```

Rules: UI never imports a worker; workers never touch the DB; only `loso-core` writes state. Engines are data (manifests), not code branches — adding an engine must not require a UI release.

---

## 3. Reuse / rewrite / reject — reference project audit

### Reuse (MIT code / patterns, with attribution, after a file-level licence check)
| Item | How |
|---|---|
| Tauri + Rust/Axum-in-binary service pattern | Re-implement the pattern; optionally reuse separable MIT modules after audit |
| Quantised model-set tiers by VRAM (BF16 9.9 GB @ ≥12 GB, Q8_0 5.1 GB @ ≥8 GB, Q6_K 4.3 GB @ ≥7 GB, Q5_K_M 4.0 GB @ ≥5.5 GB) | Copy the *tiering idea* and UX (auto-preselect, user confirms download) |
| Pinned HF revisions + SHA-256 + resumable downloads + "drop the file in by hand and it's recognised" | Re-implement in `loso-models`; this UX is excellent |
| Score ↔ MIDI conversion approach (ported upstream from YuE2-ComfyUI, Apache-2.0) | Port from the Apache-2.0 upstream, not from YuE2-Studio, to keep the chain clean |
| MIDI editor | Use upstream `signal` (MIT) directly, our own fork |
| Mastering-to-reference concept (matchering, MIT-style lineage) | Re-implement in Rust DSP; verify matchering licence at integration time |
| MCP-for-agents concept | Defer to M5+, scope it down hard (see §8.6) |

### Rewrite (ours, original)
Project/take library, lyrics & prompt workspace, Sound Profiles, GPU arbiter, license registry + Commercial-Safe Mode, model manager UI, mixer, export/release pipeline, installer branding, updater feed, telemetry (opt-in, off by default — YuE2 defaults its anonymous stats checkbox *on*; we will not).

### Reject / do not inherit
- **Winamp mode, MilkDrop visualiser, DJ decks, songbook, karaoke video, built-in player-as-a-product.** Fun, and exactly the scope creep that makes YuE2-Studio unmaintainable for a small team. A simple A/B take-compare player is in scope; a media player is not.
- **AGPL-3.0 audioMotion-analyzer** — AGPL in a closed commercial desktop product is a distribution problem. Use an MIT spectrum analyser or write one (it's an FFT + canvas).
- **GPL-2.0 A320U SoundFont** — replace with a CC0/MIT-licensed GM soundfont.
- **CC BY-NC-SA community model merges in the default catalogue** — NC + ShareAlike. They may exist as user-installed content, never as a Loso-shipped/recommended download.
- **Bundling CUDA cuBLAS DLLs.** YuE2 downloads `cublas64_13.dll`/`cublasLt64_13.dll` (~391 MB zip) on first NVIDIA start because NVIDIA's licence does not allow bundling them. We must do the same — do not "fix" this by shipping them.
- **Telemetry on by default, news feed from our server every hour.** Trust cost > value for a paid artist tool.

---

## 4. AI engines to support

Licence status below must be re-verified against the exact model card / repo at integration time and recorded in `licenses/REGISTRY.json` — licences in this space change (YuE's changed when YuE2 replaced it).

### Tier 1 — ship in prototype / v1
| Engine | Job | Licence posture | Runtime |
|---|---|---|---|
| **ACE-Step 1.5** (Turbo + SFT + Base DiTs) | Default song generation: text→song w/ vocals, cover, repaint, extract, complete | Permissive (Apache-2.0 code; 1.5 weights distributed under permissive terms — **verify exact artifact**) → **Commercial-Safe: YES** | Python worker, torch, ~6 GB VRAM |
| **YuE2** (yue2.cpp, GGUF tiers) | Score-first generation: editable score → song, covers via SheetSage2 | Code MIT; **weights CC BY-NC 4.0 + individual-creator permission; companies need a licence** → **Commercial-Safe: NO (gated)** | Native worker |
| **HTDemucs** (6-stem) | Stem separation | MIT code + weights → **YES** | Python worker (ONNX export path as a later optimisation) |
| **RVC** | Voice conversion on separated vocal | MIT code → **YES for the tool**; voice *rights* are the user's problem — enforce a consent attestation per profile (see §8) | Python worker |
| **faster-whisper / Whisper** | Lyric transcription, lyric timing | MIT / Apache-2.0 → **YES** | Python or native (whisper.cpp) |
| **llama.cpp + small instruct LLM** (e.g. Gemma / Qwen class — pick by licence at build time) | Lyrics/style writing assistant, style-by-ear tagging | Varies by model — Qwen Apache-2.0 is the safer default | Native worker |
| **Matchering-style reference mastering + loudness** | Mastering to target LUFS / reference track | Own Rust DSP | In-core |

### Tier 2 — after v1, each behind its own licence review
Stable Audio 3 (Stability Community Licence: commercial only under $1M revenue + registration — conditional, needs an in-product revenue/registration notice), Magenta RealTime 2 (weights CC-BY-4.0 — attribution plumbing required), MiniMax Music 3 (custom community licence — do not ship until counsel reads it), Basic Pitch (Apache-2.0, audio→MIDI), Mel-Band RoFormer (check weights licence), Apollo audio restoration.

### Do not ship (as bundled/recommended downloads)
MusicGen / AudioGen weights (CC BY-NC), SongGeneration/LeVo (non-commercial), MuScriptor weights (CC BY-NC 4.0), Seed-VC (GPL-3.0 — copyleft risk in a distributed bundle; permissible only as a clearly separate user-installed plugin), anything NC-SA. Rule: **NC / SA / GPL code or weights never enter the installer or the default catalogue.** They can only arrive as user-installed plugins, with the licence shown before download.

---

## 5. GPU resource management

One GPU, many hungry workers — this needs an arbiter, not hope.

1. **Probe at startup** (`loso-gpu`): vendor, model, VRAM total/free, driver version, available backends (CUDA 13 / CUDA 12 / Vulkan / CPU), via NVML for NVIDIA, DXGI + Vulkan query for AMD/Intel. Cache the result; re-probe on worker crash.
2. **Single-lease policy for v1:** only ONE heavy worker holds the GPU at a time. Generation, separation, conversion and training all queue through the arbiter. This sounds limiting; it is actually the correct call — two 6 GB models on a 12 GB card thrash and OOM. YuE2's own numbers show why: an 8 GB card already drops to 0.6× realtime on YuE2 alone.
3. **VRAM budgeting:** every engine manifest declares `vram_mb` per model-set/quant. Arbiter admits a job only if `free_vram ≥ declared + 768 MB headroom`; otherwise it first unloads the resident model (LRU), then queues. Never let torch/CUDA discover OOM by itself — a CUDA OOM often poisons the process; our failure mode is a clean "unload & retry once, then fail the job with a plain-English reason."
4. **Model residency:** last-used generation model stays resident for fast re-takes (the common loop is generate → tweak → regenerate). Idle timeout 10 min → unload. Training takes an *exclusive, non-preemptible* lease and the UI must say so.
5. **Quantisation tiers are a GPU feature, not a settings page:** auto-select BF16 / Q8_0 / Q6_K / Q5_K_M by detected VRAM (table in §3), show the size/quality trade in one line, let the user override per engine.
6. **Backend fallback chain:** CUDA 13 (driver ≥580, Turing+) → CUDA 12 → Vulkan (AMD/Intel, labelled Experimental) → CPU (labelled with an honest time estimate, e.g. "~2.5 hrs for a 3-min song on CPU" class messaging, not a spinner and a lie).
7. **CPU jobs are separate:** tempo detection, tagging, loudness — run on CPU concurrently with GPU work, capped at n−1 threads so the UI stays responsive.

---

## 6. Model downloads & installation

Copy YuE2's proven mechanics, add the licence gate it lacks:

- **Catalogue as data:** `models-catalogue/catalogue.json` — per file: engine, role, URL (HF), pinned revision, SHA-256, size, licence id, VRAM tier. Shipped with the app; updatable from a signed JSON feed so we can fix a broken pin without an app release.
- **Download manager (Rust):** resumable (HTTP Range), parallel chunks (4), verify SHA-256 before the file becomes visible to any worker, atomic rename from `.part`, shared cache across engines (the YuE2 VAE is used by generation *and* training — download once).
- **Storage:** user-chosen library root, default `%LOCALAPPDATA%\LosoStudio\models\`, portable mode = beside the exe. "Move models to another drive" is a v1 settings button, not a post-launch apology — model sets are 4–20 GB each and will fill a C: drive.
- **Licence gate before download:** every model card shows its licence in plain English + a `Commercial use: Yes / No / Conditional` badge from the registry. NC models require an explicit acknowledgement click, recorded locally. In **Commercial-Safe Mode** (a global toggle, ON by default for new installs) NC/conditional engines are hidden entirely — not greyed, hidden — and existing NC takes are badged in the library and excluded from "release pack" exports.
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
  "license": { "code": "Apache-2.0", "weights": "see-registry", "commercial_safe": true },
  "inputs":  { "style": "text", "lyrics": "text", "duration_s": "int", "seed": "int" },
  "outputs": { "audio": "asset", "provenance": "record" }
}
```

**Worker protocol (`loso-worker/1`):** JSON-RPC 2.0 over a Windows named pipe (`\\.\pipe\loso-<worker>-<pid>`), first message must present a per-launch random token (loopback/pipe is reachable by any process running as the same user — YuE2's MCP on 127.0.0.1:8791 has the same exposure; we should not repeat it unauthenticated). Methods: `health`, `load_model`, `unload_model`, `run_job` (streaming `progress` notifications), `cancel_job`, `shutdown`. Audio passes by **file path in the content-addressed asset store, never base64 over the pipe.** Workers are supervised: heartbeat 5 s, kill + restart on hang, max 2 restarts then the job fails with the worker's last log lines attached to the error.

**Trust tiers:** (1) *Bundled* — signed by LosoMedia, full capabilities. (2) *Catalogue* — third-party engines we reviewed; manifest + worker hash pinned in our signed catalogue feed. (3) *User-installed* — any folder with a manifest; runs with a visible "unverified engine" badge, no network capability declared = the UI warns if its manifest asks for `network: true`. No in-process DLL plugins for third parties — process isolation is the security model. VST3 hosting, when it comes, is its own sandboxed host process (as YuE2 does with `vst-host.exe`) because VSTs crash.

**Versioning:** protocol is semver'd; core refuses a worker whose major protocol version it doesn't speak, with a human-readable message. Manifests are validated against a JSON Schema in CI — a malformed community engine must fail at publish time, not on a user's machine.

---

## 8. Making it commercially distributable

1. **Licence registry is code, not a wiki page.** `licenses/REGISTRY.json` lists every code library, model, font, soundfont and sample we ship or recommend, with SPDX id, source URL, and commercial status. `scripts/verify-licenses.ps1` runs in CI and **fails the release build** if any bundled item is NC / SA / AGPL / GPL or missing from the registry. Generate the SBOM (CycloneDX) and the in-app Third-Party Notices screen from the same file — one source of truth.
2. **Ship no weights.** We distribute code + a catalogue. Weights download from their own publishers (HF) under their own licences, after the user sees the licence. This keeps us a tool vendor, not a weights redistributor — the distinction that matters for YuE2/SheetSage2.
3. **Commercial-Safe Mode** (§6) is the headline commercial feature: an artist can prove every take in a release pack was made with commercially-cleared engines, because provenance (§1.3) + registry make it a query, not a guess. Export a `RELEASE-LICENSE-REPORT.pdf/md` per release pack.
4. **YuE2 for LosoMedia itself:** if LosoMedia (the company) wants to *use* YuE2 weights commercially — e.g. generating catalogue music — that needs a licence from M-A-P per their MODEL_LICENSE. Shipping the gated downloader to individual creators is a different act from the company using the weights. Flag for counsel before any LosoMedia commercial release made with YuE2. ACE-Step output has no such problem.
5. **Voice rights:** RVC/voice profiles require a recorded consent attestation ("this is my voice / I have the rights holder's permission", timestamped, stored with the profile). No celebrity-voice catalogue. This is both an ethics line and the thing that keeps the product off a takedown list.
6. **Windows distribution mechanics:** Tauri NSIS installer, Tauri updater with signed `latest.json` (minisign key in CI secrets, never in repo), **EV code-signing certificate for LosoMedia** (OV certs no longer fully clear SmartScreen reputation — budget for EV or accept weeks of SmartScreen warnings), WebView2 evergreen bootstrapper, VC++ runtime shipped app-local. No hardcoded keys anywhere: updater pubkey is public-by-design; any future API keys go in Windows Credential Manager via the worker that needs them, entered by the user in Settings.
7. **Privacy as a feature:** local-first, telemetry OFF by default (opt-in, with a "show me exactly what would be sent" viewer), no account required to use the app. Accounts, if ever, are for an optional cloud tier only.

---

## 9. First working prototype (scope-locked)

**Prototype = one vertical slice, done properly:**
ACE-Step generation → take lands in library with full provenance → HTDemucs stems → simple stem mixer (mute/solo/pan/volume) → loudness-targeted WAV/FLAC/MP3 export with tags. Plus: GPU probe + model manager downloading ACE-Step + Demucs with hash verification, and the job queue surviving an app restart.

Explicitly NOT in the prototype: YuE2, RVC, training, MIDI editor, VST, MCP, accounts, cloud. If the slice feels good, we have a product. If it doesn't, no amount of YuE2 score-editing would have saved it.

Hardware floor for prototype testing: RTX 3060 12 GB (our reference "typical artist" machine), RTX 4060 8 GB (quantised/low-VRAM path), one AMD card for the Vulkan smoke test.

---

## 10. First five milestones

| # | Milestone | Exit criteria |
|---|---|---|
| **M1** | **Skeleton + trust layer** (wks 1–3) | Tauri app boots; SQLite + project folders; licence registry + CI licence gate running; GPU probe reports correctly on NVIDIA/AMD/CPU machines; model manager downloads, resumes, and SHA-256-verifies a test model. No generation yet. |
| **M2** | **Generation slice** (wks 4–7) | ACE-Step Python worker behind the named-pipe protocol; GPU arbiter with single-lease + unload; generate → immutable take + provenance in library; A/B take compare player; job survives app restart. **= the prototype in §9 minus stems.** |
| **M3** | **Finish the song** (wks 8–11) | Demucs worker (6 stems), Rust stem mixer, reference/loudness mastering, tagged exports + release pack with licence report; lyrics workspace with section templates + local-LLM assistant worker. |
| **M4** | **Artist identity** (wks 12–16) | Sound Profiles (style fingerprint: prompt pack + reference tracks + preferred engine settings, versioned); YuE2 native worker as a gated, badged non-commercial engine with score view/edit (ABC + piano-roll) and re-render; RVC worker with consent attestation. |
| **M5** | **Train + ship** (wks 17–22) | ACE-Step LoRA training worker (exclusive GPU lease, dataset prep from a folder of songs: transcription + style tagging automated); NSIS installer, EV signing, signed auto-update, SBOM + notices in-app; closed beta to 10 artists incl. a full Tape Deck / Loungin With Loso workflow test. |

MCP/agent access, VST3 hosting, MIDI editor depth, and a plugin catalogue feed are **post-M5**, in that order.

---

## 11. How Loso Studio beats its inspiration

1. **Commercial-Safe Mode + licence report per release.** YuE2-Studio cannot tell an artist whether they may sell their song. We can, per take, in writing. For working independent artists this is the whole ballgame.
2. **Artist Sound Profiles as a first-class object.** Not a LoRA file in a folder — a versioned profile combining prompt language, reference tracks, engine + settings, voice profile and LoRAs, portable between songs and exportable. "Make it sound like *me*" in one click, across engines. YuE2 has LoRA catalogues; it has no artist identity layer.
3. **One library across engines, with honest badges.** YuE2 pioneered the multi-engine library; we add per-take licence badges, cost/time stats per engine, and "re-render this take on a commercial-safe engine" as a one-click migration path from a YuE2 take to an ACE-Step take.
4. **Release pipeline, not just export.** Loudness per platform, tags, ISRC fields, cover art slot, lyrics sheet, licence report, and a DistroKid-ready folder in one action — built for how Loso actually ships (KARMA, 20 tracks, DistroKid). YuE2 exports files; we export *releases*.
5. **LosoMedia ecosystem hooks YuE2 can never have:** send a take straight to a Tape Deck collab/review queue on losojones.art, and a "Loungin With Loso" live-review export (clean intro-tagged MP3 + lyric card). Optional, local-first by default, but it's a moat made of community, not code.
6. **Scoped agent access.** YuE2 exposes 162 MCP tools — powerful and a huge support/security surface. We ship ~20 scoped tools (generate, separate, export, library read) behind the same token-auth as workers, in M5+. Agents are a feature, not the architecture.
7. **Restraint.** No Winamp skins. Every screen answers "make the song, finish the song, ship the song."

---

## 12. Major technical risks

| Risk | Severity | Mitigation |
|---|---|---|
| **Licence contamination** — one NC/GPL/AGPL artifact in the bundle poisons commercial distribution (YuE2 itself carries AGPL + GPL + NC-SA items) | **Critical** | Registry + CI gate (§8.1); no weights shipped; per-artifact verification at integration, not from blog summaries |
| **YuE2 company-use trap** — LosoMedia using YuE2 weights commercially without an M-A-P licence | **Critical** | ACE-Step is default; YuE2 gated + badged; counsel review before any company use (§8.4) |
| **Python worker packaging** — torch/CUDA version matrix, PyInstaller false-positive AV flags, 3–5 GB worker downloads | High | One torch version pinned across all Python workers; workers download on demand like models; sign worker exes; CPU-fallback builds for separation |
| **GPU fragmentation** — CUDA 12 vs 13, driver floors, AMD Vulkan silence/crash bugs (YuE2 hit exactly this on Radeon iGPUs) | High | Backend fallback chain + per-backend smoke test on first run; "Experimental" labelling is honest, not decorative |
| **WebView2 audio limits** — latency/jank if mixing is attempted in JS | High | Rust audio engine (§1.1.3); UI is control-only |
| **Scope creep toward YuE2 parity** — it has 55 releases of features; chasing them kills the schedule | High | §9 scope lock; parity is explicitly not a goal |
| **HF as single point of failure** — pinned revisions can be gated, moved, or rate-limited | Medium | Signed catalogue feed allows mirror URLs per file; manual drop-in install path; cache verification by hash, not by source |
| **Voice-cloning abuse / takedowns** | Medium | Consent attestation, no celebrity catalogue, provenance on converted takes |
| **SmartScreen / signing reputation** | Medium | EV cert from day one of public builds; consistent publisher identity |
| **Training data rights for LoRAs** — users training on uncleared catalogues | Medium | Dataset manifest requires a rights declaration; profiles default to private/local |
| **Three-agent coordination overhead** — parallel proposals diverging | Low | This document is a proposal for Loso's decision; disagreements (§0, §1.1.2, §3 Reject list) are stated, not smoothed over, per the collaboration directive |

---

## Appendix — key facts relied on (checked 2026-12-06)
- YuE2-Studio: MIT code; Tauri/React UI; Rust/Axum service in-binary at 127.0.0.1:8791; yue-server (yue2.cpp, C++/CUDA, GGUF) at 127.0.0.1:18087; separate trainer + VST host processes; NSIS installer + signed updater; 162 MCP tools.
- YuE2 model sets: BF16 9.9 GB (≥12 GB VRAM), Q8_0 5.1 GB (≥8 GB), Q6_K 4.3 GB (≥7 GB), Q5_K_M 4.0 GB (≥5.5 GB); weights pinned + SHA-256 from Serveurperso/YuE2-GGUF.
- YuE2-3B/VAE weights: CC BY-NC 4.0 + individual-creator monetisation permission (MODEL_LICENSE, 2026-09-16); companies need a licence. SheetSage2 + decoder companion: CC BY-NC 4.0, no carve-out. Bundled audioMotion-analyzer: AGPL-3.0. A320U SoundFont: GPL-2.0. MIDI editor `signal`: MIT. Score/MIDI port source YuE2-ComfyUI: Apache-2.0.
- Performance anchors (YuE2, 3-min song): RTX-class 24 GB ≈ 1 min; 12 GB ≈ 2 min; ≤8 GB ≈ 5 min; CPU ≈ 2.5 hrs. LoRA training: NVIDIA RTX 30+, ≥11 GB VRAM.
- ACE-Step / Demucs / RVC licence postures per §4 — **each to be re-verified against its exact model card before integration and recorded in the registry.**
