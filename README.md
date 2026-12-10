# blAIne AV Studio (BAVS)

blAIne AV Studio is a governed, data-driven audiovisual creation and production platform under development. Its intended purpose is to unify particle simulation, visual rendering, animation, native audio, structured project authoring and AI-assisted creative direction through a reusable multimedia engine.

**Current maturity:** functional particle-engine foundation and bounded creative-production prototypes; not yet an integrated multimedia editor or commercial release.

## Product vision

The studio is intended to let creators describe productions through structured scenes, assets, effects, timing and bounded engine parameters rather than writing a new program for each animation. Visuals and audio belong to a shared project and master timeline. Editor tools and AI assistance operate on controlled project state; deterministic runtime components retain execution authority.

Intended capability areas include particle effects, animation, scene composition, materials and shaders, lighting and cameras, native audio, asset management, preview and export. Three-dimensional particle sculpture, custom artwork and lettering, procedural atmospheric effects and audio-reactive visuals are explored extensions. Exact subsystem boundaries and first-release scope remain subject to governed decisions.

## What exists today

- C++20/CMake engine library and minimal studio executable.
- CPU particle simulation with deterministic emission, motion, lifetime and capacity management; automated tests.
- SDL-based wordmark demonstration, image-derived particle targets, scene evaluation and rendering tests.
- Historical and preferred HD MP4 export tools, manifests, contact sheets and luminance auditing.
- Kimbers Kreations visual development, approved storyboard assets, production handoffs, a preserved basic particle-wordmark video and its Python reconstruction script.

The preferred blAIne Home Platform demonstration assembles 247,142 image-derived targets over four seconds, holds the finished artwork for three seconds and fades to black over half a second. Its 1920 × 1080, 60 FPS export has controlled-environment repeatability and validation tooling. These are production-specific demonstrations, not a general-purpose project renderer.

## Creative productions

### blAIne Home Platform

Six historical wordmark revisions progressed from mask-based proof through image-derived artwork, edge cleanup and luminance correction. The preferred revision corrects synchronized rasterization brightness discontinuities. Generated MP4s 01–06 were intentionally excluded from Git under their original authorization; tooling and evidence are preserved.

The next authorized hierarchical revision proposes 774 large particles progressively splitting into 247,142 fine targets. Completion remains unverified.

### Kimbers Kreations

This production explores custom lettering, moving clouds, electrical arcs, local illumination and progressive calligraphic formation. Approved white-cloud and lightning directions and storyboard references are preserved. The later handwriting refinement direction remains outstanding or unverified.

The recovered [particle-wordmark video](artifacts/kimbers-kreations/Kimbers-Kreations-particle-wordmark.mp4) and [reconstruction script](tools/kimbers-kreations/render_kimbers_kreations.py) are a basic two-color wordmark on black using URW Bookman, not the completed cinematic cloud-and-lightning production or an exact recovery of original external uploads.

## Commercial direction

Historical discussions explore an accessible particle creation application as a possible product built on the broader engine: custom text and fonts, imported artwork, configurable effects, animated logos, 3D particle objects and downloadable video or overlays. Subscription models, premium effects, export allowances and an artist preset marketplace were discussed. These are exploratory opportunities, not approved pricing, licensing or release commitments.

## Architecture and development direction

The candidate architecture separates structured project state, master timing, visual and audio evaluation, editor and AI controls, and preview/export paths. GACP preserves development authority and continuity; it does not replace media-processing runtime components.

The next architectural transition is from production-specific programs to reusable project and effect definitions. Potential subsequent increments include shared timing, native audio, interactive authoring, expanded visual effects, bounded AI integration and productization. This is an assessment of direction, not authorization to implement or a replacement for the governed roadmap.

Steam Deck is the primary development context. Desktop Linux, web, Android, Fire TV, OBS, television and rendered video are explored host, client, capture or delivery contexts, not promises of platform parity. The Fire TV offline flashing guide is related device-preparation work, not evidence of a deployed AV Studio runtime.

## Repository guide

| Path | Purpose |
| --- | --- |
| engine/ | Core library and particle simulation |
| apps/studio/ | Minimal studio executable |
| apps/wordmark-demo/ | Visual demonstration and source artwork |
| tests/ | Particle and wordmark tests |
| tools/wordmark-export/ | Historical and preferred export tooling |
| tools/kimbers-kreations/ | Python reconstruction renderer |
| design/kimbers-kreations/ | Creative decisions, storyboard and handoffs |
| artifacts/kimbers-kreations/ | Preserved production output |
| docs/ | Candidate architecture and technical evidence |
| extracted_chats/ and extracted_chats_local_archive/ | Historical conversation archives |

## Documentation and validation

- [Project definition](docs/project-definition.md), [architecture](docs/architecture.md), [audio-visual timeline](docs/audio-visual-timeline-model.md), [roadmap](docs/roadmap.md)
- [Particle core](docs/particle-core.md), [wordmark proof](docs/wordmark-particle-proof.md), [historical exports](docs/wordmark-history-export.md), [preferred export](docs/wordmark-preferred-export.md)
- [Kimbers Kreations design](design/kimbers-kreations/README.md), [Fire TV guide](docs/fire-tv-sloane-complete-offline-flash.md)
- [Governance](docs/governance-and-continuity.md), [agent guidance](AGENTS.md), [current project status](PROJECT_STATUS.md)

The preferred export contract can be checked with `tools/wordmark-export/export-wordmark-preferred.sh --check`; the complete export requires the documented SDK and FFmpeg tooling. The Python reconstruction requires NumPy, Pillow, FFmpeg/ffprobe and its specified system font.

## Governance and release status

Recovered owner intent, accepted implementation slices, continuity baselines, candidate designs and open decisions must remain distinct. Follow GACP and repository guidance for substantive development. The full editor, native audio engine, general project format, shared timeline runtime and product-facing AI integration are not implemented. LICENSE is empty; no commercial release or distribution policy is established.
