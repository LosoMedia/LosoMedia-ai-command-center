# Loso DAW — 10 must-have plugins, and how we'd build our own

A sourced shortlist of the 10 essential plugins for Loso Jones's vocal-forward hip-hop and R&B work, with commercial references, the DSP behind each, and a plan for original stock devices in Loso DAW. This is a spec only. No code.

## Contents

- [The shortlist](#the-shortlist)
- [Comparison](#comparison)
- [1. Parametric EQ](#1-parametric-eq)
- [2. Compressor](#2-compressor)
- [3. Pitch correction and tuning](#3-pitch-correction-and-tuning)
- [4. Reverb](#4-reverb)
- [5. Delay](#5-delay)
- [6. Saturation and distortion](#6-saturation-and-distortion)
- [7. True-peak limiter and loudness](#7-true-peak-limiter-and-loudness)
- [8. De-esser](#8-de-esser)
- [9. Sampler, and a simple synth later](#9-sampler-and-a-simple-synth-later)
- [10. Meter and analyzer](#10-meter-and-analyzer)
- [Build path](#build-path)
- [Suggested build order](#suggested-build-order)
- [Sources](#sources)

> **Spec only, prices as of December 6, 2026, America/Chicago.** These ten are original stock devices for Loso DAW, not clones of anyone else's product, UI, or presets. Prices below are vendor or major-retailer figures checked today and they change often, especially Waves and sale pricing. Confirm on the vendor page before buying anything. This plan is written to fit the Loso DAW product spec: finish a song with stock devices first, host third-party plugins later, and keep models out of the audio path.

## The shortlist

For Loso Jones, a modern producer-artist who writes, records, and releases vocal-forward hip-hop and R&B, these ten categories are the ones a session actually cannot finish without. The list is weighted toward a lead-vocal chain and a release bounce, then a pad sampler for beats. A dedicated stereo-imager plugin is useful later, but it is not in the ten: Mid/Side already belongs in the EQ, and a correlation readout belongs in the meter.

```mermaid
flowchart TB
  in["Vocal take"] --> pitch["Tune\nLive or note editor"]
  pitch --> eq1["EQ\nSubtractive cleanup"]
  eq1 --> deess["De-esser"]
  deess --> comp["Compressor\nOften two stages"]
  comp --> sat["Saturator"]
  sat --> eq2["EQ\nPresence and air"]
  eq2 --> sends["Delay and reverb sends"]
  sends --> lim["Limiter on the master"]
  lim --> meter["Meter\nLUFS and true peak"]
```

That path is a typical starting shape, not a law. Pitch can sit later if you prefer to compress a raw performance first. Reverb and delay should almost always be sends, not inserts, so the dry lyric stays in front. The sampler lives on instrument tracks, not on the vocal. The meter should observe the master and should not change the sound.

## Comparison

The original brief presented these as three comparison views. All three are included here.

### Overview

| Device | Job | Difficulty | DAW phase |
|---|---|---|---|
| EQ | Cleanup, tone, mid/side pocket | Moderate | Phase 1 |
| Compressor | Leveling and punch | Moderate | Phase 1 |
| Pitch | Live tune and note edit | Very hard | Phase 2 |
| Reverb | Plate and chamber space | Hard | Phase 1 |
| Delay | Slap, throws, ducking | Moderate | Phase 1 |
| Saturator | Harmonic warmth and grit | Moderate | Phase 1 |
| Limiter | True-peak release loudness | Hard | Phase 1 |
| De-esser | Sibilance on fast delivery | Moderate | Phase 1 |
| Pad Sampler | Kits, one-shots, slices | Hard | Phase 2 |
| Meter | LUFS, true peak, spectrum | Moderate | Phase 1 |

### Commercial

| Device | Industry references | List or street |
|---|---|---|
| EQ | FabFilter Pro-Q 4 | $199 list |
| Compressor | FabFilter Pro-C 3; Waves CLA-76 | $199; CLA-76 $29.99 at Sweetwater today |
| Pitch | Antares AutoTune; AutoTune Pro 11; Celemony Melodyne 5 | $250; $450; Assistant $249, Studio $699 |
| Reverb | Valhalla VintageVerb; FabFilter Pro-R 2 | $50; $199 |
| Delay | Soundtoys EchoBoy; Valhalla Delay | $199 list ($69 sale); $50 |
| Saturator | Soundtoys Decapitator; FabFilter Saturn 2 | $199 list ($69 sale); $149 |
| Limiter | FabFilter Pro-L 2; iZotope Ozone 12 | $199; Standard $219, Advanced $499 (on sale today) |
| De-esser | FabFilter Pro-DS | $199 list |
| Sampler | NI Kontakt 8; Xfer Serum 2 | $149.50 listed; $249 |
| Meter | Youlean Loudness Meter; Voxengo SPAN | Free tiers; Youlean PRO is a paid upgrade |

### Build

| Device | Learn from (permissive first) | Key gotcha |
|---|---|---|
| EQ | RBJ cookbook; Airwindows (MIT) | Dynamic bands and linear-phase latency |
| Compressor | Giannoulis/Reiss JAES; Airwindows (MIT) | Ballistics that punch without clicking |
| Pitch | Signalsmith Stretch (MIT) | GPL tuners cannot go in a closed DAW |
| Reverb | Freeverb; Airwindows verbs (MIT) | Metallic, ringing tails |
| Delay | Tempo-synced circular buffer | Clicks when time changes |
| Saturator | Oversampled waveshaping; Airwindows | Alias fizz on hooks |
| Limiter | ITU-R BS.1770 true-peak; lookahead | Pumping, overshoot past 0 dBTP |
| De-esser | Split-band sidechain dynamics | Dulls the whole vocal |
| Sampler | sfizz (BSD-2); JUCE sampler | Warp and voice-count edge cases |
| Meter | libebur128 (MIT); BS.1770 | A meter must never change audio |

Phase numbers follow the Loso DAW product spec: Phase 1 is record, arrange, and bounce with stock effects; Phase 2 is vocals and beats, including the pitch editor and pad sampler.

## 1. Parametric EQ

An EQ cuts mud, boxiness, and harshness, and it adds presence and air so a vocal sits on a dense beat. Every professional hip-hop and R&B chain starts here because problems in 200–400 Hz, 500 Hz–1 kHz, 2–5 kHz, and 8–12 kHz show up on almost every recorded vocal. Dynamic bands matter when a hook is harsh only on the loud notes. Sources: https://sauceaudio.com/blog/best-plugins-for-hip-hop-vocals/ and https://pluginera.com/best-rb-vocal-plugins-for-2026/.

| | |
|---|---|
| Commercial references | FabFilter Pro-Q 4, $199 list at https://www.fabfilter.com/shop/pro-q-4-equalizer-plug-in. Tokyo Dawn TDR Nova is a widely used free dynamic EQ (not open source). |
| DSP in plain terms | Most mix EQs are cascaded biquad IIR filters (peaking, shelves, high-pass, low-pass) using the Robert Bristow-Johnson audio EQ cookbook. A spectrum view is a windowed FFT drawn on top, not the filter itself. Dynamic EQ is a band whose gain is driven by an envelope follower, like a compressor that only acts in one frequency region. Linear-phase EQ uses FIR or FFT filtering and adds latency, so it is a mix or master tool, not a tracking tool. |
| Open-source references | RBJ cookbook: https://www.w3.org/2011/audio/audio-eq-cookbook.html. Airwindows EQs, MIT, at https://github.com/airwindows/airwindows. JUCE's dsp IIR helpers if the DAW already uses JUCE. |
| Difficulty | Moderate. Static biquads are well-trodden; a clear analyzer UI and stable dynamic bands are the real work. |
| Key gotcha | Poor coefficient updates click when a band is moved; very high Q or naive high-sample-rate bilinear transforms can go unstable. Linear-phase modes must report latency to the host or the vocal will smear against the beat. |
| Loso twist | Ship listen-maps for a Loso Jones vocal (rumble below ~80–100 Hz, mud, box, presence, air) as starting points, not copied factory presets. Include Mid/Side so a beat can be narrowed in the vocal range without a separate imager. Recall this device inside traveling vocal-chain presets. |

## 2. Compressor

A compressor evens a performance so verses and ad-libs stay in the pocket, and a fast first stage adds the punch rap vocals need on a heavy low end. Hip-hop chains usually stage two compressors rather than crushing with one: a fast FET-style grab, then a slower optical-style leveler. Source: https://sauceaudio.com/blog/best-plugins-for-hip-hop-vocals/.

| | |
|---|---|
| Commercial references | FabFilter Pro-C 3, $199 list (Pro-C 2 is discontinued) at https://www.fabfilter.com/shop/pro-q-4-equalizer-plug-in. Waves CLA-76, a FET-style vocal and drum staple, was $29.99 at Sweetwater today (https://www.sweetwater.com/store/detail/CLA76--waves-cla-76-compressor-limiter-plug-in); Waves street prices swing widely. An optical second stage is often a CLA-2A or Softube Tube-Tech CL 1B style leveler. |
| DSP in plain terms | A feed-forward compressor measures the incoming level with an envelope follower (peak or RMS), computes gain reduction from threshold, ratio, and knee, then applies that gain to a possibly delayed copy of the audio. Attack and release are the rise and fall of that envelope. Feedback designs listen after the gain stage and feel more "vintage." Lookahead delays the audio so the detector can act before a transient arrives. The standard modern reference is Giannoulis, Massberg, and Reiss, *Journal of the Audio Engineering Society*, 2012: https://joshreiss.github.io/documents/2012/GiannoulisMassbergReiss-dynamicrangecompression-JAES2012.pdf. |
| Open-source references | The JAES paper above. Airwindows compressors, MIT. Contrast PRESS, MIT, at https://github.com/imjimmi/contrast/. Study analog time-constants; do not copy a trademarked 1176 or LA-2A control layout. |
| Difficulty | Moderate for a clean digital compressor. Convincing program-dependent "analog" feel is harder. |
| Key gotcha | Too-fast release on low notes creates distortion (the envelope tracks the waveform). Too-fast attack on poorly interpolated gain creates clicks. Stereo link and lookahead must stay consistent or the image wobbles. |
| Loso twist | Offer two original staged modes, for example Rap punch and R&B glide, as a fast stage plus a slow stage in one device. Include a mix control for parallel compression and a sidechain high-pass so kick energy does not pump the vocal. These are new names and curves, not branded hardware clones. |

## 3. Pitch correction and tuning

Pitch tools are part of the modern hip-hop and R&B sound, from nearly invisible verse correction to a tight, locked hook. Loso DAW already specifies a live corrector and a note-by-note editor as a daily vocal surface, not a hidden expert window. Antares remains the real-time standard; Celemony Melodyne remains the detailed editorial standard.

| | |
|---|---|
| Commercial references | Antares' own buyer's guide lists AutoTune at $250, AutoTune Pro 11 or AutoTune Advanced at $450, and AutoTune Unlimited at $35 a month or $210 a year: https://www.antarestech.com/blog/your-first-plugin-purchase-a-complete-beginners-guide. Melodyne 5 Assistant is $249 and Melodyne 5 Studio is $699 at https://shop.celemony.com/. A 2026 product announcement also listed AutoTune 2026 at $300 perpetual (https://www.recordingmag.com/news/introducing-autotune-2026/), so confirm the live purchase page before buying. |
| DSP in plain terms | First detect pitch (autocorrelation, YIN / pYIN, or a similar estimator). Then shift the signal toward a scale or a drawn note. Common resynthesis methods are PSOLA (splice pitch periods), a phase vocoder or other frequency-domain stretch, and newer time-domain stretchers. Retune speed is how quickly the output is pulled to the target; very fast settings become the classic hard-tune effect. Formant preservation keeps the voice from sounding like chipmunk or monster when pitch moves. A graph or note editor stores a pitch curve you can split, flatten, or glide. |
| Open-source references | Signalsmith Stretch, MIT, is the most useful permissive library: https://github.com/Signalsmith-Audio/signalsmith-stretch/. Rubber Band is excellent but GPL-2 unless you buy a commercial license (https://www.breakfastquay.com/rubberband/license.html). Autotalent and zita-at1 are GPL study pieces only, not ingredients for a closed-source DAW. |
| Difficulty | Very hard. This is the longest, riskiest stock device, which is why it sits in Phase 2 after a basic tuner. |
| Key gotcha | Detection errors on breaths, esses, and stacked ad-libs create warbles. Low-latency live mode and high-quality offline mode need different tradeoffs. GPL pitch code cannot be linked into a closed Loso DAW. Do not use the names Auto-Tune, AutoTune, or Melodyne, and do not copy their graphs or control layouts. |
| Loso twist | Two musical styles, for example Verse natural and Hook tight, plus key and scale from the session chord track. The Phase 2 vocal editor should tune, split, add vibrato or drift, and align doubles to the lead, with every change visible and undoable. Keep this a performance editor, not a generative singer. |

## 4. Reverb

Reverb places the vocal in a space so it does not sound pasted on the beat. Too much wash buries rap consonants; too little sounds dry and amateur. Plate and chamber characters are the usual hip-hop and R&B starting points, almost always on an aux send with pre-delay and a high-pass on the return. Sources: https://sauceaudio.com/blog/best-plugins-for-hip-hop-vocals/ and https://pluginera.com/best-rb-vocal-plugins-for-2026/.

| | |
|---|---|
| Commercial references | Valhalla VintageVerb, $50, 22 algorithms including plate, chamber, and hall, at https://valhalladsp.com/shop/reverb/valhalla-vintage-verb/. FabFilter Pro-R 2 is $199 list. |
| DSP in plain terms | Algorithmic reverb builds a dense field of echoes. The classic teaching design is Freeverb: parallel comb filters and all-pass diffusers (a Schroeder-style network). Higher-quality rooms and plates usually use a feedback delay network (FDN), sometimes with a Dattorro-style plate topology, plus early reflections, damping, and gentle modulation so the tail does not ring like a spring. Convolution reverb plays back a measured impulse response; it is realistic but less flexible and heavier, and it is not required for a first stock verb. |
| Open-source references | Freeverb (widely reimplemented; JUCE's stock Reverb is in this family). Airwindows Chamber, Verbity, and MatrixVerb, MIT. Dragonfly Reverb and zita-rev1 are strong but GPL, so treat them as study only unless Loso DAW is itself GPL-compatible. |
| Difficulty | Hard to make musical. A basic Freeverb is easy; a dense, non-metallic plate or chamber is not. |
| Key gotcha | Undiffused delays sound like a flutter echo or a metal box, especially on vocals. Modulation that is too wide choruses the pitch of the singer. Long tails without a high-pass fill up the kick and 808. |
| Loso twist | Default to send use, 100 percent wet. Offer a short plate or chamber for rap clarity and a longer, darker hall for slower R&B, with tempo-aware pre-delay so lyrics stay in front, and an automatic high-pass on the return. |

## 5. Delay

Delay is the other half of vocal space: slapback for depth, tempo-synced eighths or dotted-eighth throws for hooks, and occasional stereo ping-pong. In this genre it is a musical effect, not just an echo, and it belongs on a send so you can ride throws. Soundtoys EchoBoy is the usual commercial benchmark; Valhalla Delay is the affordable workhorse.

| | |
|---|---|
| Commercial references | Soundtoys EchoBoy, $199 list and $69 on sale today at https://www.soundtoys.com/product/echoboy/. Valhalla Delay, $50, listed among Valhalla's $50 tools at https://audiopluginpicker.com/. |
| DSP in plain terms | A circular buffer stores recent audio and reads it back at a chosen delay time. Fractional times need interpolation (linear is cheap; cubic or sinc is cleaner). Feedback, optional filters, and mild saturation or modulation create tape or analog character. Tempo sync converts note values into samples from the host BPM. Ducking uses an envelope of the dry vocal to turn the echoes down while the singer is talking, then lets them bloom in the gaps. |
| Open-source references | A tempo-synced buffer is standard textbook DSP. Airwindows delays, MIT. The MIT-licensed delay in https://github.com/jcurtis4207/Juce-Plugins is a readable full plugin example (still requires a JUCE license to ship). |
| Difficulty | Moderate. |
| Key gotcha | Changing delay time without interpolation or a crossfade clicks or pitch-sweeps. Feedback above unity howls. Unfiltered low end in the loop turns the mix to mud. |
| Loso twist | Ship a slap preset and a dotted-eighth hook-throw preset, both tempo-locked, with ducking so repeats sit under the next line. A width or ping-pong control is enough stereo motion without a separate imager. |

## 6. Saturation and distortion

Saturation adds harmonics so a vocal or a drum bus feels thicker and louder without turning the fader up. On rap vocals the aim is character, not breakup; hooks can take more grit than verses. It is the stage many chains skip and then wonder why the vocal feels thin. Source: https://sauceaudio.com/blog/best-plugins-for-hip-hop-vocals/.

| | |
|---|---|
| Commercial references | Soundtoys Decapitator, $199 list and $69 on sale today at https://www.soundtoys.com/product/. FabFilter Saturn 2, a multiband saturator, is $149 list. |
| DSP in plain terms | Waveshaping pushes samples through a nonlinear curve (tanh, cubic, arctan, and similar). Gentle curves make low-order harmonics (warmth); harder curves make distortion. Because a nonlinearity creates frequencies above Nyquist that fold back as harsh aliasing, serious designs oversample, shape, then downsample with a good filter. Different curves emphasize even or odd harmonics. Optional tone or punch filters keep the grit out of the muddy lows and the sharp esses. |
| Open-source references | Airwindows Density and related shapers, MIT. ChowDSP utilities (BSD-style) for oversampling building blocks. Again, study hardware character; do not clone a Decapitator or console name. |
| Difficulty | Moderate. A clean oversampled shaper is straightforward; a whole palette of "circuits" is a longer taste project. |
| Key gotcha | No oversampling means alias fizz, especially on bright hooks and 808s. Too much drive on a de-essed vocal can bring the esses right back. |
| Loso twist | Two amount ranges, for example Verse clean and Hook grit, with a default that adds weight without frying consonants. Useful on the vocal, the drum bus, and the mix bus in small doses. |

## 7. True-peak limiter and loudness

The master limiter is the last gain stage before a DistroKid-ready bounce. It catches peaks, raises perceived loudness, and must not let true-peak overs sneak into a lossy stream encode. This is how Loso DAW ships a consistent release and promo hook without a third-party mastering suite.

| | |
|---|---|
| Commercial references | FabFilter Pro-L 2, $199 list. iZotope Ozone 12, the current Ozone suite, lists Elements at $55, Standard at $219, and Advanced at $499, with lower sale prices observed today at https://izotope.com/collections/ozone. |
| DSP in plain terms | A brickwall limiter is a very high-ratio compressor with lookahead: detect the upcoming peak, find the gain that keeps it under the ceiling, take the most severe reduction in a short window (often a couple of milliseconds), and delay the audio to match. True-peak detection oversamples the signal, as described in ITU-R BS.1770, because inter-sample peaks can exceed the digital sample peak after a DAC or an MP3/AAC encode. Document: https://www.itu.int/dms_pubrec/itu-r/rec/bs/R-REC-BS.1770-4-201510-S!!PDF-E.pdf. Release behaviour is the art: too fast pumps and distorts; too slow sounds quiet and squashed. |
| Open-source references | ITU-R BS.1770 for true-peak and loudness measurement. libebur128, MIT, for the loudness side (https://github.com/jiixyj/libebur128). Airwindows limiters, MIT, as character study, not a complete true-peak solution. |
| Difficulty | Hard to make loud, clean, and overshoot-free across genres. |
| Key gotcha | A limiter that only watches sample peak will still clip after encoding. Lookahead adds latency that the host must know about. Over-limiting kills punch in the kick and the vocal transients. |
| Loso twist | Export presets aimed at a DistroKid WAV: common streaming normalization still clusters near -14 LUFS integrated, with true-peak headroom often around -1 dBTP so encodes survive. Confirm current platform documents when the exporter is built. Offer a separate promo-hook bounce if short clips need to feel more aggressive, and keep loudness-matched reference A/B out of the export path, as the DAW spec already requires. |

## 8. De-esser

Fast rap delivery and bright R&B hooks produce sharp s, sh, and t sounds, usually somewhere in the 5–9 kHz region. A de-esser tames those bursts so the vocal can stay bright without fatiguing the listener. Leaving it out is how a mix sounds cheap on earbuds.

| | |
|---|---|
| Commercial references | FabFilter Pro-DS, $199 list, often cited as the current lead split-band de-esser (https://sauceaudio.com/blog/best-plugins-for-hip-hop-vocals/). Waves DeEsser is a common cheaper alternative and is frequently discounted. |
| DSP in plain terms | A de-esser is a compressor whose detector listens to a band-passed or otherwise filtered sidechain in the sibilant range. Wideband designs turn the whole vocal down when an ess hits, which can sound like a lispy duck. Split-band (or "frequency-selective") designs reduce only the sibilant band, which is why they keep chest and body intact. Lookahead and a listen key make it easier to set threshold and center frequency. |
| Open-source references | The same feed-forward compressor maths as above, plus a tunable band-pass detector. A clear MIT-licensed plugin example is the de-esser in https://github.com/jcurtis4207/Juce-Plugins (JUCE license still applies if you ship a JUCE binary). |
| Difficulty | Moderate. |
| Key gotcha | A threshold that is too low, or a band that is too wide, dulls the whole performance and lisps the lyric. The right frequency moves with the singer and the microphone, so a listen mode is not optional. |
| Loso twist | Default the detector to a 5–9 kHz starting region suited to rapid delivery, use split-band reduction so the body stays, and include a listen key. Save it inside the same lead, double, and hook chains as the EQ and compressor. |

## 9. Sampler, and a simple synth later

The instrument side of this list is a pad sampler first, not a flagship wavetable synth. Hip-hop and R&B sessions live on kits, one-shots, sliced loops, and vocal chops. A deep synth can come later; Serum-scale design is not required to finish Phase 2 beats. The Loso DAW spec already calls for a 16-pad drum sampler in that phase.

| | |
|---|---|
| Commercial references | Native Instruments Kontakt 8 listed at $149.50 USD on its product page today (https://www.native-instruments.com/en/products/komplete/samplers/kontakt-8/). Xfer Serum 2 is $249 at https://xferrecords.com/products/serum-2/. These are the market anchors for "sampler" and "synth," not devices to copy. |
| DSP in plain terms | A sampler plays back recorded audio, usually with an ADSR amplitude envelope, velocity, and pitch via resampling (or a higher-quality stretch for larger intervals). A slicer finds transients and maps slices to pads. Looping, start-point, and choke groups make kits playable. A later simple synth can be subtractive (oscillator, filter, envelope) or a modest wavetable; that is a different, smaller product than a Kontakt or Serum competitor. |
| Open-source references | sfizz, BSD-2-Clause, a serious SFZ sample player: https://github.com/sfztools/sfizz. JUCE includes sampler building blocks if that is the DAW framework. Surge XT and Vital are superb synth references but are GPL-3 or AGPL, so they are study-only for a closed product. |
| Difficulty | Hard once slice, warp, polyphony, and file-format edge cases are included. A basic one-shot pad player is moderate. |
| Key gotcha | Naive pitch-shifting of chops sounds grainy. Voice stealing, choke groups, and large samples will glitch if memory and disk streaming are careless. Do not ship other people's kit libraries without a license. |
| Loso twist | A 16-pad instrument with one-shot and sliced-loop modes, warp that follows session tempo, and a couple of original hip-hop and R&B starter kits. Keep a path to browse samples from past Loso Jones projects. Add a small synth layer only after the sampler is reliable. |

## 10. Meter and analyzer

A meter does not change the sound. It tells you whether a mix will translate: integrated and short-term loudness, true peak, dynamics, a spectrum, and stereo correlation. For DistroKid releases and for Review mode, this is as essential as the limiter. It should be in Phase 1 so every other stock device can be judged.

| | |
|---|---|
| Commercial references | Youlean Loudness Meter is a widely used free loudness meter with a paid PRO upgrade and lifetime updates (https://youlean.co/youlean-loudness-meter/); confirm the current PRO price on that page. Voxengo SPAN is a free FFT analyzer with true-peak, EBU R128, and correlation features (https://www.voxengo.com/product/span/). |
| DSP in plain terms | LUFS follows ITU-R BS.1770 and the EBU R128 practice: K-weighting filters, mean-square energy in overlapping blocks, gating, then a loudness number that tracks perceived level better than a simple peak or RMS meter. True-peak uses oversampled peak detection from the same recommendation. A spectrum analyzer is a windowed FFT. A correlation meter compares mid and side, or left and right, to show if the mix is collapsing in mono. |
| Open-source references | libebur128, MIT: https://github.com/jiixyj/libebur128. ITU-R BS.1770: https://www.itu.int/dms_pubrec/itu-r/rec/bs/R-REC-BS.1770-4-201510-S!!PDF-E.pdf. EBU R128 is the broadcast loudness companion to that measurement. |
| Difficulty | Moderate, because the measurement library already exists. The work is accuracy, true-peak, and a readable UI. |
| Key gotcha | The meter must be look-only. If it sits in a slot people might "print" it, it still has to pass audio bit-accurately. Incorrect gating or weighting gives confident, wrong LUFS numbers. |
| Loso twist | Show LUFS integrated, short-term, range, and true peak on the master, with a streaming or DistroKid-oriented preset and a spectrum plus correlation view. Use the same readout in Review mode and in the promo export drawer. Never let the meter, or a reference track, ride along into the bounced file. |

## Build path

Stock devices should be internal first, living in the Loso DAW mixer and in chain presets, so a song can be finished with no third-party plugins. Once the engine is stable, the same processors can also be exported as VST3 on every platform, Audio Units on Mac, and CLAP as an open modern format. AAX can wait unless Pro Tools users become a real requirement. That matches the DAW spec: host VST3 and AU for other people's plugins later; do not start as a browser-only app.

**Framework recommendation.** Stay with the DAW spec's default: a native engine, with JUCE as the practical way to share UI, audio I/O, and stock DSP between the host and the devices. JUCE is dual-licensed. AGPLv3 means sharing corresponding source if you convey the program. The commercial JUCE 9 licence is free (Starter) up to $20,000 revenue, Indie at $40 per user per month or $800 perpetual up to $300,000 revenue, and Pro at $175 per user per month or $3,500 perpetual above that: https://juce.com/get-juce/. Faust is excellent for prototyping DSP; GRAME's FAQ says the compiler's LGPL does not apply to generated code, but you must still check each Faust library and architecture file (https://faustdoc.grame.fr/manual/faq/). iPlug2 is a zlib-style permissive plugin framework if a later standalone plugin line should avoid JUCE fees (https://github.com/iPlug2/iPlug2). Rust nih-plug (ISC) is an option for new devices, with extra care around the VST3 SDK license; CLAP is the easier first format there.

**What to use, and what only to read.** Prefer MIT, BSD, zlib, and ISC code (Airwindows, sfizz, libebur128, Signalsmith Stretch, iPlug2). GPL or AGPL projects (Surge XT, Vital, Autotalent, zita-at1, Dragonfly, Rubber Band without a paid license) can be studied, but linking them into a closed Loso DAW would require opening the product or buying a commercial license where one exists.

> **Names, UIs, and presets are not raw material.** Do not use other companies' trademarks as product names, and do not copy distinctive skins, graphs, or factory presets. Auto-Tune / AutoTune, Melodyne, Pro-Q, VintageVerb, EchoBoy, Decapitator, Ozone, CLA-76, Kontakt, Serum, 1176, LA-2A, and Tube-Tech are other people's marks. Building an original EQ, tuner, or plate from public DSP papers and permissively licensed code is the legal path. Marketing a "clone of X" or reproducing a trademarked faceplate is not.

## Suggested build order

Build the devices in the order the DAW can actually use them. A meter first means every later processor can be heard honestly. Pitch waits until Phase 2 because it is the hardest, and a simple tuner can cover tracking until then.

1. **Meter.** LUFS, true peak, a basic spectrum, and correlation. Phase 1. Nothing else can be signed off without this.
2. **EQ.** Minimum-phase parametric bands, high-pass, shelves, and an analyzer. Add Mid/Side and dynamic bands once the static EQ is stable.
3. **Compressor.** Feed-forward peak and RMS, attack, release, ratio, knee, makeup, mix, and a sidechain high-pass. Staged Rap punch / R&B glide modes can follow.
4. **Limiter.** Lookahead true-peak ceiling so Phase 1 can bounce a release-shaped master. Wire DistroKid and streaming targets after the numbers are trusted.
5. **Delay, then reverb.** Tempo-synced delay with ducking is the faster win. Then a short plate or chamber and a longer hall, send-first, with pre-delay and a return high-pass.
6. **De-esser and saturator.** These complete a stock vocal chain. Both can still ship in Phase 1 if the first five are solid; otherwise they are the start of Phase 2.
7. **Pad Sampler.** Phase 2. Sixteen pads, one-shots, slicing, and tempo follow. A small synth is later, not part of this first instrument.
8. **Pitch correction.** Phase 2. Live low-latency correction first, then the note editor, double alignment, and Verse natural / Hook tight styles. This is the last stock device because it is the hardest to make musical.

No implementation is scheduled by this page. The Loso DAW spec still stands: do not start building until that spec is reviewed and a stack is chosen. This document is the plugin chapter of that plan.

## Sources

Prices and product facts were checked December 6, 2026, America/Chicago. Genre practice is drawn from current vocal-chain writeups; DSP claims are drawn from the papers and libraries named above.

1. [FabFilter shop (Pro-Q 4, Pro-C 3, Pro-L 2, Pro-DS, $199 list)](https://www.fabfilter.com/shop/pro-q-4-equalizer-plug-in) — fabfilter.com
2. [Antares: first plugin purchase guide (AutoTune pricing)](https://www.antarestech.com/blog/your-first-plugin-purchase-a-complete-beginners-guide) — antarestech.com
3. [Celemony Melodyne 5 Studio](https://shop.celemony.com/cgi-bin/WebObjects/CelemonyShop.woa/wa/shopEntry?article=500&task=displayDetail) — shop.celemony.com
4. [Valhalla VintageVerb, $50](https://valhalladsp.com/shop/reverb/valhalla-vintage-verb/) — valhalladsp.com
5. [Soundtoys EchoBoy](https://www.soundtoys.com/product/echoboy/) — soundtoys.com
6. [iZotope Ozone 12](https://izotope.com/collections/ozone) — izotope.com
7. [Youlean Loudness Meter](https://youlean.co/youlean-loudness-meter/) — youlean.co
8. [Voxengo SPAN](https://www.voxengo.com/product/span/) — voxengo.com
9. [Best plugins for hip-hop vocals, 2026](https://sauceaudio.com/blog/best-plugins-for-hip-hop-vocals/) — sauceaudio.com
10. [Best R&B vocal plugins, 2026](https://pluginera.com/best-rb-vocal-plugins-for-2026/) — pluginera.com
11. [Giannoulis, Massberg, Reiss: compressor design, JAES 2012](https://joshreiss.github.io/documents/2012/GiannoulisMassbergReiss-dynamicrangecompression-JAES2012.pdf) — joshreiss.github.io
12. [ITU-R BS.1770-4, loudness and true-peak](https://www.itu.int/dms_pubrec/itu-r/rec/bs/R-REC-BS.1770-4-201510-S!!PDF-E.pdf) — itu.int
13. [Audio EQ Cookbook (RBJ)](https://www.w3.org/2011/audio/audio-eq-cookbook.html) — w3.org
14. [JUCE 9 licensing](https://juce.com/get-juce/) — juce.com
15. [Airwindows source, MIT](https://github.com/airwindows/airwindows) — github.com
16. [libebur128, MIT](https://github.com/jiixyj/libebur128) — github.com
17. [Signalsmith Stretch, MIT](https://github.com/Signalsmith-Audio/signalsmith-stretch/) — github.com
18. [sfizz, BSD-2-Clause](https://github.com/sfztools/sfizz) — github.com
19. [iPlug2 license (zlib-style, commercial use allowed)](https://github.com/iPlug2/iPlug2/blob/master/LICENSE.txt) — github.com
20. [Faust FAQ on generated-code licensing](https://faustdoc.grame.fr/manual/faq/) — faustdoc.grame.fr
