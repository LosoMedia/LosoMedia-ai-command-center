# Loso DAW (working title) — Product Spec

A sourced look at Flowave, the free Apple-silicon DAW at [flowave-daw.com](https://www.flowave-daw.com/), and a spec for Loso Jones's own DAW. This is a product brief only. No code.

**Sources:** [Flowave official site](https://www.flowave-daw.com/), [VI-Control thread](https://vi-control.net/community/threads/flowave.177344/), [YouTube: The Future of Music Production Isn't AI Songs. It's This.](https://www.youtube.com/watch?v=77AimOugBvs)

## Contents

- [What Flowave offers](#what-flowave-offers)
- [Features the site says ship in the public beta](#features-the-site-says-ship-in-the-public-beta)
- [AI, privacy, and the audio engine](#ai-privacy-and-the-audio-engine)
- [What was not found, and early reactions](#what-was-not-found-and-early-reactions)
- [Core features to replicate](#core-features-to-replicate)
- [Architecture approach](#architecture-approach)
- [Tech stack suggestions](#tech-stack-suggestions)
- [UI layout concepts](#ui-layout-concepts)
- [What to change or improve](#what-to-change-or-improve)
- [Phased MVP roadmap](#phased-mvp-roadmap)
- [Sources](#sources)

> **The reference product was found.** The shipping name is Flowave (one w), at https://www.flowave-daw.com/. The spelling Flowwave and the domain flowwave-daw.com do not appear to be this product. This page is a spec for Loso Jones's own DAW under the working title Loso DAW. It does not use Flowave's name or branding as the product name. Feature claims about Flowave come from that site unless another source is named. This research did not install or test the beta. Facts are as of December 6, 2026, America/Chicago.

## What Flowave offers

Flowave is a free, local, full-studio DAW in public beta. It is built so an optional AI assistant can operate the software — track setup, routing, editing, vocal tuning and alignment, automation, plugins, and samples — while the user still writes and records the music. The site states it contains no generative music model, and that every assistant-created track, clip, note, automation line, and plugin setting remains ordinary editable material.

| | |
|---|---|
| Official name | Flowave |
| Official site | https://www.flowave-daw.com/ |
| Platform | Local macOS app for Apple silicon (M-series). Windows and Linux are planned, with order based on a demand poll. No date is given. |
| Browser or cloud app | Not offered. The product is described as local software on the user's machine. |
| Price | Free, with no track caps or locked exports claimed. Optional donations via Stripe. No extra Flowave subscription for the assistant. |
| Status | Public beta. The site says things can go wrong, songs are ordinary files on disk, beta songs will open in later versions, and bugs are reported from Help › Report a Bug… |
| Plugin formats | VST3 and Audio Units, with native windows and full state recall. AAX, CLAP, and VST2 are not mentioned. |
| Export | WAV, AIFF, FLAC, MP3, and MIDI. Mix or every track. Reference tracks are said to be excluded from export. |
| Other-DAW import | Not as whole project files. Multi-track audio, or audio plus MIDI, into a folder, then the assistant can set the session up. |
| Built-in devices | The FAQ says the beta does not offer many built-in devices yet, with more planned. Named utilities include a 16-pad Drum Sampler, Tuner, Gain, Meter, visual Splitter, Live Pitch Corrector, and pitch editor. |

## Features the site says ship in the public beta

The homepage lists 30 features across six categories as available in the public beta today. These are vendor claims, not independently verified here.

| Area | What the site says ships now |
|---|---|
| Recording and arrange | Unlimited audio, instrument, group, and bus tracks; high-contrast console faders and metering; markers and arrangement sections; tempo and time-signature changes; track and bus freeze; bounce in place; take lanes, quick comping, and hands-free retakes; warping, transient slicing, phase-locked multi-mic editing; clip normalize, reverse, and pitch transpose; tempo tracks that can map bars to a free take; song templates, track presets, and a self-contained song folder with unused-media cleanup and missing-file location. |
| Mix and routing | Visual Splitters in a track chain for parallel, multiband, mid/side, and sidechain paths; stereo or dual-mono plugin paths; live plugin A/B; reusable plugin chains; loudness-matched reference A/B that bypasses the master; LUFS metering. |
| Vocals and pitch | Built-in live pitch correction and a non-destructive note-by-note pitch editor (split, vibrato, drift, glide); automatic alignment and harmony tuning of large stacks (the site cites 8, 12, or 16 tracks) against the lead, with every note still editable; on-device speech recognition for jump-to-lyric; audio-to-MIDI transcription. |
| MIDI and stock tools | 16-pad drum sampler; piano roll with MPE per-note expression and MIDI step entry; MIDI effects ahead of instruments; chord track the assistant can read; musical typing keyboard; smooth automation; instant MIDI controller mapping. |
| Hardware and modular | External MIDI hardware synths and outboard inserts with automatic round-trip latency compensation (Ping); a dedicated Mod screen with sample-accurate CV, clocks, LFOs, shapers, envelope followers, Mod-Forge (63 custom shapes), CV Utility, and CV Triggers; CV Instrument with 1V/Oct calibration and CV In; MIDI CC, pitch bend, and pressure modulators with saved presets. |
| AI and workflow | Optional assistant: sign in with a Claude or ChatGPT account, connect an Anthropic, OpenAI, or compatible API key, run a local model, or turn the assistant off and work by hand. Cross-project recall of chains, plugin settings, routing, modulators, MIDI, and samples from older Flowave projects. Twenty bundled plain-text skills in skills/*.md, plus user-saved routines. Multiple assistant conversations in one song at once, with plugin screenshots or hardware photos attached. Voice dictation from a key command, MIDI button, foot pedal, or paired phone or tablet Talk button. A Plugin Knowledge Base so the assistant can work with third-party plugins. |

Named screens on the site are Edit, Mix, Mod, and Assistant. Custom UI tabs beside Edit, Mix, and Mod are listed as in development, as is assistant-led organization of samples, amp profiles, presets, and song folders.

## AI, privacy, and the audio engine

The site's privacy section and FAQ are unusually specific, and they are still first-party claims.

- Flowave says it never uploads recordings, audio, lyrics, or song files to its own servers, and that on-device dictation and lyric search run locally.
- The assistant talks to the provider the user connects, and can read only the open song plus folders added to Allowed Folders. A local model is said to keep data on the machine, with the caveat that running local models well needs higher-grade hardware.
- The site disclaims liability for how a third-party AI provider handles data, and notes that paid accounts at major providers often allow opting out of training.
- Crash reports are optional, shown on first start, can be switched off in Settings › Privacy, and are said never to include sound, words, songs, or their names.
- The FAQ states that sound never passes through the AI and never waits for it. The assistant uses Flowave functions from outside the audio engine, so monitoring, recording, and physical controllers do not depend on it.
- The only public engine details found: it is described as an Apple silicon audio engine with sample-accurate delay compensation, live-identical lossless exports, and Ping-based hardware latency compensation. No sample rate, buffer size, language, or framework (for example JUCE) is published.

## What was not found, and early reactions

No public documentation was found for a project file extension, an open-source repo, Discord, or a named founder on the official site. Multi-user or remote project collaboration is not mentioned. The phone or tablet remote is a Talk button for the assistant, not a collaborative DAW. The marketing site is an Astro app on Vercel; that describes the website, not the DAW's audio engine.

Independent coverage is thin and very new. The official homepage was last modified December 5, 2026, 3:51 AM CT. A VI-Control thread started the same day at 12:16 PM CT. A promotional video by Leonardo Caminati, *The Future of Music Production Isn't AI Songs. It's This*, points to the official download at https://www.youtube.com/watch?v=77AimOugBvs. The site itself does not name him, so his exact role is not treated as a confirmed fact here.

> Another vibe-coded daw. which has the philosophy that what ai should be doing is setting things up so we don't have to, not making the music for us. An idea I happen to go along with.
>
> — Brentishere, VI-Control, December 5, 2026

> It looks kind of cool, but (from one of their examples) I fail to see why I would type a verbal command to the AI to lower the drum bus by 2dB, or even say it as a voice command, when it would be much quicker to do that by moving a fader?
>
> — SupremeFist, VI-Control, December 5, 2026

Other VI-Control replies were split: interest in farming repetitive setup work, skepticism about not wanting to learn a DAW, and dislike of AI-generated promo video. YouTube comments observed December 6, 2026, were mostly encouraging. The clearest requests were a Windows build, a video or picture track for scoring, and a more polished conventional UI than the beta shows. One commenter said vocal tuning and alignment are the main slog they would gladly hand off; others said they already enjoy the rest of production by hand.

Nearby names that are not this DAW: https://flowave.pro/ is a free browser chord synthesizer and visualizer; https://www.flowave.com/ is a Byron Bay yoga practice; https://www.flowstatedaw.com/ is FlowState, a separate browser beat DAW.

## Core features to replicate

Loso DAW should aim at the same job Flowave states clearly: a real, hand-editable studio for recording and finishing songs, not a prompt-to-song generator. Replicate the production core first. Copy the philosophy of an optional assistant that drives software, not music. Do not treat Eurorack, CV, and deep modular tools as required for the first versions, even though Flowave ships them in beta.

**Must have in the product, even if later phases ship them.** Multi-track audio and MIDI; arrange view with markers and sections; mixer with groups and buses; take lanes and comping; warp and slice; stock effects good enough to finish a song; bounce of the mix and of stems; a project that is a folder of ordinary files on disk; templates and vocal-chain recall; a piano roll; a drum pad or sample slicer; built-in pitch correction and a pitch editor; plugin hosting once the engine is stable.

**Worth matching from Flowave's workflow ideas.** Assistant optional and fully off-able. Everything the assistant does is visible and editable by hand. Sound never routes through a model. Cross-project recall of vocal chains, routing, and plugin settings. Plain-text skills the user can read and share. Hands-free retakes and jump-to-lyric or jump-to-section. Loudness-matched reference A/B and LUFS metering. Self-contained archives and missing-file repair.

**Defer or skip unless a later brief demands them.** Sample-accurate CV, 1V/Oct calibration, Eurorack Mod screen, Neural Amp Modeler and TONE3000 amp browsing, and custom in-app UI extension tabs. Those are real Flowave features, but they are not the shortest path for a hip-hop and R&B artist workflow.

## Architecture approach

The diagram is a recommended shape for Loso DAW, inferred from what a full studio needs and from Flowave's public split between the audio engine and the assistant. It is not a published Flowave architecture.

```mermaid
flowchart TB
  io["Audio and MIDI I/O"] --> engine["Realtime audio engine\nNo AI in the audio path"]
  engine --> tracks["Tracks, clips, and MIDI"]
  tracks --> mixer["Mixer, stock FX, plugin host"]
  mixer --> export["Mix, stems, promo packs"]
  project["Project folder on disk\nOpen files, easy backup"] --> tracks
  assistant["Optional assistant\nEdits the session only"] -.->|session edits| tracks
  live["Live and review surfaces"] -.->|later| engine
```

**Audio engine.** A native realtime engine with predictable latency, sample-accurate delay compensation, freeze and bounce, and exports that match what was heard. Keep models, network, and UI work off the audio thread. Inferred target: the common 44.1 and 48 kHz session rates, with higher rates if the interface allows; exact policy can wait until implementation.

**Plugin hosting.** Host VST3 on every platform, plus Audio Units on Mac, in a separate process where possible so a crashed plugin does not take down the session. Recall full plugin state in the project and in chain presets. AAX and CLAP can wait. Browser-only hosting cannot realistically match this, which is why a web-only first version is a poor fit if plugins are in scope.

**Project format.** Use a self-contained song folder of ordinary files, not a locked opaque blob. Keep a readable session document (for example JSON or a similar structured text file), audio and MIDI media beside it, and presets or skills as plain files. Support collect-and-save, unused-media cleanup, and missing-file search. Do not invent a closed format that other tools cannot leave. Offer stem-plus-MIDI import from other DAWs, as Flowave does, rather than promising foreign project open.

**Sync and collaboration.** Flowave does not advertise multi-user editing. For Loso DAW, stay offline-first. Phase 1 is local files the user already knows how to copy and back up. Later, optional folder sync (iCloud, Dropbox, or a simple project-share zip) is enough for many independent artists. Real-time co-editing and cloud sessions are a later phase, not an MVP requirement. A live or review mode can share a playback view without being a full collaborative DAW.

**Offline.** Recording, playback, mixing, plugins, and export must work with no network and with the assistant off. If an assistant is added, it is a plug-in brain the user brings (API key, signed-in provider, or local model), scoped to the open song and explicitly allowed folders, with the same non-upload stance Flowave claims for the DAW itself.

## Tech stack suggestions

No public source names Flowave's implementation stack, so the options below are suggestions for Loso DAW, not a reverse-engineering of Flowave. The tradeoff that matters most is plugin hosting and low-latency I/O versus easy distribution.

| Approach | Fit | Tradeoffs |
|---|---|---|
| Native engine (JUCE or Tracktion Engine, C++) | Best default if the goal is a serious desktop studio | Industry path for VST3 and AU, audio drivers, and MIDI. Heavy to staff and to build. UI can stay in the framework or sit in a thinner shell. Highest chance of matching Flowave-class plugin and hardware behavior. |
| Rust engine plus a desktop shell (for example Tauri) | Strong if the team prefers Rust and a web-like UI | Good memory safety and a modern app shell. Plugin hosting, Audio Units, and pro I/O still mean a large native effort; the hard problems do not disappear. Less off-the-shelf DAW infrastructure than JUCE. |
| Web Audio and AudioWorklet, with WASM DSP | Good for a companion, a sketchpad, or a live/review surface | Easy to share a link, including for song reviews or a TikTok Live helper. Weak for third-party VST3 or AU hosting, professional audio-interface control, low-latency monitoring, and offline plugin-based mixing. Not recommended as the only engine if Loso DAW is meant to replace a desktop DAW. |

### Recommended direction

- Desktop-native audio engine first, designed so Windows and later Linux can share it, rather than a Mac-only dead end.
- A small, excellent stock device set so a song can be finished with no third-party plugins, then add VST3 and AU hosting.
- Optional web or companion surfaces later for Loungin With Loso and song reviews, talking to the same project or to exported stems, not replacing the engine.

### What to avoid early

- Starting as a browser-only DAW and hoping plugin hosting will arrive later.
- Putting any model, cloud call, or chat UI on the audio thread, or requiring a login to open a song.
- Spending the first year on modular CV, extension tab SDKs, or generative music features.

## UI layout concepts

Flowave presents Edit, Mix, Mod, and Assistant as primary screens, with high-contrast console faders. Early comments already ask for a more conventional, polished layout. Loso DAW should feel like a clear studio first. The assistant is a panel, not the only way to find a fader.

**Arrange view.** Timeline of audio and MIDI clips, arrangement sections (intro, verse, chorus, hook), markers, tempo and time-signature changes, take lanes, and a locators or cycle range for loop record. A thin chord lane can sit above the tracks once MIDI is in place.

**Mixer.** Channel strips with input, stock inserts, sends, pan, fader, meter, mute, solo, and group or bus assignment. A clear master with LUFS and true-peak, plus a reference-track A/B that never goes to export. Chain presets visible on the strip, not buried.

**Piano roll.** Standard note editing, snap, scale highlight, velocity, and step entry. MPE can come later. Keep a musical typing keyboard for sessions without a controller.

**Browser.** One sidebar for this project's media, user samples, stock devices, chain presets, templates, and past projects for recall. Search should find a vocal chain from an older Loso Jones song without closing the session.

**Vocal editor.** A dedicated pitch and timing view on the selected vocal clip: note-by-note tune, align doubles to the lead, and keep every correction visible and reversible. This is a daily tool for the genre, not a hidden expert window.

**Assistant panel (optional).** A dock the user can hide. Typed or spoken requests, a log of what changed, and an undo for assistant edits. Never required to mix, record, or export.

**Live and Review (Loso-specific).** A simple performance and listening layout: large transport, upcoming sections, talkback or mic check, and an output path meant for a live stream or OBS. A Review mode loads one track or a small set, supports timestamped comments, and exports a note list for a song review show.

**Promo export drawer.** One place to bounce a DistroKid-ready master, a stem pack (drums, instruments, lead vocal, backgrounds, acapella, instrumental), and short tagged hooks for TikTok or Instagram. Loudness and file-name conventions should be preset, not reinvented each time.

## What to change or improve

These changes are tailored to Loso Jones: a hip-hop and R&B independent artist who distributes through DistroKid, reviews songs, and hosts TikTok Live shows as Loungin With Loso. They also answer early public criticism of Flowave without copying its brand.

- **Ship a usable conventional UI from day one.** Voice and chat can speed setup, but lowering a drum bus must stay a fader move. Do not design a product you have to talk to in order to use.
- **Go cross-platform earlier than Flowave has.** The loudest public request for Flowave is Windows. Design the engine for Windows and Mac together so Loso DAW is not trapped on Apple silicon.
- **Finish songs with stock devices, not a plugin shopping list.** Flowave's FAQ admits the beta has few built-in devices. Loso DAW should include a solid vocal chain (pitch, EQ, de-esser, compression, delay, reverb), drum processing, and a simple mastering limiter before plugin hosting is done.
- **Vocal-chain presets that travel.** One-click recall of Loso Jones's go-to lead, double, and hook chains, including routing and sends, pulled from past projects. This is more valuable here than a general-purpose modular toolkit.
- **Stem and promo export built for release and content, not only a bounce menu.** DistroKid-ready WAV masters with loudness targets, plus labeled stems and short tagged hooks for TikTok Live, Reels, and review clips. File names and loudness should be consistent every time.
- **A Live mode for Loungin With Loso.** Easy playback of songs or stems, a clear now-playing view, talkback, and a documented path into TikTok Live or OBS (virtual audio output or similar). The DAW should be safe to leave running on a stream without hunting through edit tools.
- **A Review mode for song reviews.** Load a submission, mark timestamps, A/B against a reference, jot notes, and export a comment list. That is closer to the show's actual work than a Eurorack CV screen.
- **Keep the no-generative-music line, and say it plainly.** Independent artists distributing original work need confidence that the session is their performances and their plugins. An assistant that routes, tunes, and recalls chains is in scope. A model that writes the song is not.
- **Treat reliability as a feature.** Flowave is honest that it is a beta and can break. Loso DAW should emphasize crash-safe saves, automatic backups, and a project folder the user can copy. Avoid the perception of a vibe-coded toy, even if an assistant is part of the workflow later.
- **Video later, but plan the slot.** A commenter asked Flowave for mov or mp4 import for scoring. A simple video or vertical-clip lane would also help TikTok content. It is not MVP, but the arrange view should not be designed in a way that makes a picture track impossible.

## Phased MVP roadmap

A full studio DAW is a multi-year product. The phases below are a build order, not a promise of dates. Spec only; nothing here has been scheduled or approved for development.

1. **Phase 1 — Record, arrange, bounce.** Multi-track audio, a basic piano roll, mixer with volume, pan, mute, and solo, click and markers, audio I/O, a small stock set (EQ, compressor, reverb, delay, limiter, tuner, meter), a folder-based project, and export of a stereo mix plus a simple stem pack. A song can be recorded and released with no assistant and no third-party plugins.
2. **Phase 2 — Vocals and beats.** Take lanes and comping, warp and slice, a drum pad sampler, a vocal pitch and alignment editor, and saved vocal-chain presets. Templates for a hip-hop or R&B vocal session (lead, doubles, hook, ad-libs, beat bus, vocal bus).
3. **Phase 3 — Plugins, recall, and release export.** VST3 hosting (and AU on Mac), chain and session recall across projects, loudness-matched reference A/B, LUFS metering, and a DistroKid-oriented export preset (WAV master, stem names, loudness target).
4. **Phase 4 — Optional assistant.** Bring-your-own key or local model, fully off-able, never in the audio path, scoped to allowed folders. Plain-text skills for mix prep, vocal alignment, and chain recall. Every assistant edit is visible and undoable.
5. **Phase 5 — Live, review, and promo.** Loungin With Loso live layout, song-review timestamps and note export, and a promo drawer for tagged hooks and shareable stem packs. This is the first phase that is uniquely shaped around Loso Jones's shows and release cadence.
6. **Phase 6 — Later platform and collaboration.** Windows and Mac parity if not already there, Linux if demand appears, a simple video or clip lane, and optional project-share or folder sync. Real-time multi-user editing only if there is a clear need. Custom UI tabs are last, not first.

> **Scope check.** Phases 1 and 2 are the real MVP: Loso Jones can record, tune, arrange, and bounce a release-ready song. Everything after that is how the product becomes a studio and a show tool. Do not start implementation until this spec is reviewed and a stack is chosen.

## Sources

Primary evidence is the official Flowave homepage, read December 6, 2026. Community reaction is limited to the pages below, observed the same day.

1. [Flowave official site](https://www.flowave-daw.com/) — flowave-daw.com. Page last modified Dec 5, 2026, 3:51 AM CT.
2. [Optional donation page](https://donate.stripe.com/9B600ibgX93L5EA2Co2wU0f) — Stripe.
3. [VI-Control thread: Flowave](https://vi-control.net/community/threads/flowave.177344/) — vi-control.net. Started Dec 5, 2026, 12:16 PM CT.
4. [The Future of Music Production Isn't AI Songs. It's This.](https://www.youtube.com/watch?v=77AimOugBvs) — YouTube · Leonardo Caminati.
