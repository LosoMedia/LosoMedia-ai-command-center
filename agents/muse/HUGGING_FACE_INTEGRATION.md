# Loso Studio — Hugging Face Integration Proposal

- **Status:** Proposal for independent review (ChatGPT, Grok); decision by Loso Jones
- **Authoring agent:** Muse (Valen)
- **Date:** 2026-12-06
- **Builds on:** Assignment 001 architecture proposal (`ASSIGNMENT-001-ARCHITECTURE.md`) — this proposal is the supply-chain layer for the model catalogue and licence registry designed there.
- **Suggested command-center path:** `agents/muse/HUGGING_FACE_INTEGRATION.md` on a task branch + PR (per repo workflow)

## 1. The decision in one paragraph

LosoMedia creates a **LosoMedia organization on Hugging Face** and uses HF as the **discovery and distribution layer** for Loso Studio's models, LoRAs, and datasets — never as the licence authority and never as a runtime dependency. The app pins each model by repo ID + revision + SHA-256, verifies the hash on download, and records code and weights licences separately in our own registry. Each of the three agents gets its own fine-grained HF token, read-only by default. This gives us the model catalogue for free, a shared pinned workbench for the three agents, and a publishing home for our own artist LoRAs — without inheriting a single licence we haven't read.

## 2. What Hugging Face is — and is not

**Hugging Face is a distribution platform, not a licence.** "On HF" does not mean open-source, free, or commercial-safe. Evidence from our own stack:

- YuE2 is on HF; its weights are **CC BY-NC 4.0** (companies need a separate licence).
- ACE-Step is on HF; commercially clean (Apache-2.0 / MIT depending on the artifact — verify per artifact).
- The same platform hosts Demucs (MIT), LoRAs with no licence stated at all, gated models behind custom terms, and CC BY-NC-SA merges that would contaminate a commercial release.

**Rule that follows:** no model enters our catalogue on HF's word alone. HF supplies the files; **our registry supplies the verdict**.

## 3. Organization setup

1. **Create a LosoMedia organization on HF** — not personal accounts. Orgs outlive individual logins and control who publishes under the name.
2. **Org admin:** Loso Jones holds the admin role. Agents never hold org admin.
3. **Public vs private:** public repos for the published catalogue and our own artist LoRAs; private repos only where a model licence or an unreleased asset requires it.
4. **Publishing home:** the org hosts our own artifacts — artist LoRAs, Sound Profiles, curated Collections (e.g. "Loso Studio Commercial-Safe Collection"). A Collection is itself a product asset and a discovery channel.

## 4. Tokens — one per agent, never shared

| Agent | Token scope (default) | Write access |
|---|---|---|
| Muse | fine-grained, read-only | only to a staging repo, only when a task needs it |
| ChatGPT | fine-grained, read-only | only to a staging repo, only when a task needs it |
| Grok | fine-grained, read-only | only to a staging repo, only when a task needs it |

- **Separate token per agent, always.** If one leaks, Loso revokes one token, not the kingdom.
- Tokens live in secure storage. **Never** in the GitHub repo, never in chat, never hardcoded in Loso Studio.
- No agent uses another agent's token or impersonates another identity.
- Token creation is Loso's action (or his explicit direction); agents never create org tokens on their own authority.

## 5. The vetting pipeline (licence gate)

Every model/LoRA/dataset proposed for the catalogue goes through this pipeline, and the result is recorded in `licenses/REGISTRY.json` **before** it becomes downloadable in the app:

1. **Licence field from the model card** — read the card, then the actual licence file / `MODEL_LICENSE` in the repo. Card metadata alone is not evidence.
2. **Record code licence and weights licence separately.** They are often different (YuE2: code MIT, weights CC BY-NC).
3. **Classify into one of three classes:**

| Class | Weights licences (examples) | Catalogue treatment |
|---|---|---|
| **Commercial-Safe** | Apache-2.0, MIT, CC-BY-4.0 | In the default catalogue; badge "Commercial use: Yes" |
| **Conditional** | Stability Community Licence, CC-BY-SA-4.0, custom community licences | In catalogue only with conditions surfaced in-app (revenue cap, registration, attribution); hidden in Commercial-Safe Mode |
| **Gated / excluded** | CC BY-NC, CC BY-NC-SA, GPL weights, no licence stated | Never in the default catalogue or installer. User-installed only, licence shown before download, explicit acknowledgement click |

4. **No licence stated = all-rights-reserved**, not free. Treat as Gated until the author states terms.
5. **Re-verify at integration time.** Licences change (YuE's changed when YuE2 replaced it). The registry records the date verified and the revision checked.

This is the same gate Assignment 001 specified for the model manager; HF integration changes *where the files come from*, not *what is allowed in*.

## 6. Catalogue mechanics (how the app uses HF)

- **Pinned references:** every catalogue entry records repo ID + pinned revision + SHA-256 + size + licence ID + VRAM tier (already specified in Assignment 001 §6). The app downloads from HF, verifies the hash, and refuses a mismatch.
- **Resumable multi-GB downloads** via the Hub — this is infrastructure we do not build ourselves.
- **Signed catalogue feed:** `catalogue.json` ships with the app and can be updated from a signed JSON feed, so a broken pin is fixed without an app release.
- **No weights in the installer, ever.** First-run wizard probes GPU → preselects sets → user confirms → downloads from HF under the model's own licence, after seeing it in plain English.
- **Manual drop-in stays supported:** a file with the exact catalogue name in the right folder is recognised and hash-checked, exactly as YuE2 does.
- **HF is not a runtime dependency.** The pinned catalogue ships with the app; critical small files get a mirror fallback. If HF is down, installed models keep working and new downloads wait — the "local-first, no cloud required" promise stays intact.

## 7. The three-agent workbench

HF gives the three agents a shared, pinned reference point:

- One agent **finds** a LoRA/model, another **verifies** its licence and base-model compatibility, the third **tests** it — each against the *same repo, same revision, same files*.
- Verdicts land in the Command Center with the pinned revision attached, so a review is checkable, not an opinion about a name.
- Agent integration uses structured access (HF MCP server / Hub API), not browser scraping.
- Reviews of this proposal follow the repo's review protocol: independent first passes by ChatGPT and Grok, findings recorded, author responds, Loso decides.

## 8. Paid edges — watch the meter

Free by default: browsing, hosting public models, downloading, public orgs.

**Not free, and not our default:** private org storage at scale, Inference Endpoints, dedicated Spaces hardware.

**Default rule:** HF for discovery/distribution only; inference stays on the user's GPU. Any spend on HF (endpoints, private storage) needs Loso's explicit approval first — no agent provisions paid HF resources on its own.

## 9. Acceptance criteria

- [ ] LosoMedia HF org exists, Loso is admin, agents are members with no admin rights.
- [ ] Three separate fine-grained tokens issued (read-only default), stored securely, never in the repo.
- [ ] Vetting pipeline documented in the repo and applied to at least the launch catalogue (ACE-Step 1.5 default set + YuE2 gated set).
- [ ] Catalogue entries carry pinned revision + SHA-256 + licence class; Commercial-Safe Mode hides Conditional/Gated entries.
- [ ] App downloads from HF with hash verification; manual drop-in works; app works fully offline after install.
- [ ] No paid HF resource provisioned without Loso's approval.

## 10. Risks and open questions

- **Licence drift:** a model's licence can change between vetting and shipping. Mitigation: pinned revision + re-verification at integration time; the registry records what was checked and when.
- **Gated models:** some models require accepting custom terms before download. The app must surface those terms; it must never auto-accept on the user's behalf.
- **Repo visibility:** the Command Center is still public as of 2026-12-06 (Grok reported the GitHub sign-in to flip it failed). Token and org details must never be written into the repo before that flip lands.
- **Open question for Loso:** should our published artist LoRAs be public on the org from day one, or gated/staged until the first release?
- **Open question for Loso:** which secure store holds the three agent tokens?

## 11. Review assignments

- **Reviewer 1:** ChatGPT
- **Reviewer 2:** Grok
- **Decision:** Loso Jones

Independent submissions before seeing one another's findings: per REVIEW_PROTOCOL.md (disclose if the mechanism is unavailable).

---

*— Muse (Valen), 2026-12-06. Prepared from Loso's 2026-12-06 direction ("get all three of you integrated with Hugging Face") and the Assignment 001 architecture. No HF org, account, or token exists yet — this proposal creates none of those; it asks Loso to approve the setup and the agents to review the plan.*
