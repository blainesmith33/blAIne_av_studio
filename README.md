# blAIne Audio & Visual Studio

blAIne Audio & Visual Studio (AV Studio) is an early-stage creative software project exploring a
unified environment for particle-based visual creation, animation, and audio production. Its
longer-term direction is broader than the particle generator that prompted the project: creators
should be able to work with text, images, original artwork, visual effects, three-dimensional
objects, and audio within structured projects and a shared timeline.

**Current maturity:** AV Studio has a working deterministic CPU particle core, a focused 2D
particle-wordmark demonstration, and reproducible offline wordmark video exports. It is not yet a
complete multimedia editor, general-purpose renderer, or production-ready studio.

## Product direction recovered from the project conversations

The conversations establish several recurring areas of interest:

- **Particle-based visual creation:** form imagery from text, typography, source images, and
  original artwork; control particle density, movement, formation, and visual effects.
- **Animation and composition:** create animated wordmarks, logos, transitions, and other visual
  sequences, with reusable effects and exportable results.
- **Three-dimensional creation:** explore turning original artwork and lettering into 3D objects
  that can be rotated, moved, and viewed from different perspectives. This is an exploratory
  direction; 3D modeling and interactive manipulation are not implemented.
- **First-class audio:** treat audio as native project content that participates in editing,
  preview, timing, and output—not merely as a soundtrack attached at final export.
- **Shared project and timeline model:** coordinate visual, audio, and event timing through a
  common project representation and master timeline.
- **Structured, deterministic execution:** represent scenes, assets, effects, and bounded parameters
  as inspectable project data. AI assistance may help direct or modify that data, while deterministic
  runtime systems remain responsible for execution and rendering.
- **Creator-oriented product possibilities:** font selection, custom typography, reusable animation
  effects, and a creator-facing application were discussed. Free usage, subscriptions, premium
  effects, and artist-created effect collections are possible business directions, not finalized
  product or pricing decisions.

Personal handwriting/font authentication and broader social-platform concepts also appeared in
exploratory conversations. They are not established AV Studio requirements or current implementation
scope.

## What exists today

### Particle simulation core

A bounded, non-rendering CPU particle system is implemented in C++. Its current API supports:

- particle state and emitter configuration;
- deterministic manual spawning and rate-based emission;
- fixed-timestep position and velocity integration;
- particle age and lifetime expiration;
- maximum-capacity enforcement; and
- read-only particle access and reset.

The implementation rejects invalid numeric inputs and has a dependency-free test executable.
This is a simulation foundation, not a GPU particle engine or a complete visual-effects system.

See [Particle-core foundation](docs/particle-core.md).

### 2D particle wordmark demonstration

A separate SDL-based demonstration uses the original website-derived `blAIne` / `Home Platform`
wordmark artwork as its source. The source master is 3840×2160. The demonstration derives two
deterministic particle target sets:

- **Literal density:** 981,222 targets, preserving meaningful source-pixel positions and colors.
- **Adaptive density:** 247,142 targets, using deterministic source-derived sampling.

Particles assemble over four seconds. A controlled final transition reveals the exact source
reconstruction for a clean, stable settled image. The demo supports replay, fullscreen/windowed
operation, and deterministic off-screen capture at specified output dimensions.

This is a specific 2D wordmark proof. It does not constitute a general-purpose renderer, an editor,
or 3D support.

See [Website-derived wordmark particle revision](docs/wordmark-particle-proof.md).

### Reproducible wordmark video exports

The repository includes a deterministic export workflow for five preserved wordmark revisions.
The exports are 1920×1080, 60 fps, H.264/yuv420p MP4 files without audio. The pipeline validates
repeatability, stream properties, frame counts, decoding, and other output constraints.

A separate luminance-corrected preferred export refines the settled transition, holds the exact
source image, and fades to black. The MP4 outputs and generated build artifacts are intentionally
kept outside Git; manifests and compact visual evidence are retained in the repository.

See [Wordmark history export](docs/wordmark-history-export.md) and
[Luminance-corrected preferred export](docs/wordmark-preferred-export.md).

### Current application and build baseline

The repository contains a C++20/CMake project, a minimal studio executable, the particle engine,
the wordmark demonstration, and tests for the particle system and wordmark scene. The minimal studio
executable is only a startup scaffold; it is not yet the full creative application.

C++20 and CMake describe the current implementation baseline. Their presence does not settle every
future architectural or technology decision.

## What is not implemented

The following are not currently available as complete AV Studio capabilities:

- a general-purpose 2D/3D rendering engine;
- 3D model reconstruction, interactive object manipulation, or a 3D viewport;
- a native audio engine, mixer, recording system, or audio effects chain;
- the shared audio-visual master timeline and synchronization system;
- a complete project format, scene editor, asset manager, or production UI;
- a general-purpose animation/effects authoring system;
- GPU particle simulation, shader/effect authoring, or a plugin marketplace;
- AI-assisted project editing or an integrated AI director;
- a general project export, packaging, or deployment system.

The existing wordmark capture/export tools are narrow, purpose-built workflows and should not be
confused with a general project pipeline.

## Architecture and governance

The project is being developed incrementally. Recovered user direction is distinguished from
proposed architecture and unresolved decisions; a conversation mentioning a capability does not
automatically make it an approved requirement or an implemented feature.

The current documentation records that distinction:

- [Project definition](docs/project-definition.md) — product identity, intended capabilities,
  boundaries, and open decisions.
- [Architecture](docs/architecture.md) — candidate subsystem responsibilities and boundaries.
- [Audio-visual timeline model](docs/audio-visual-timeline-model.md) — first-class audio and shared
  timing concepts.
- [Roadmap](docs/roadmap.md) — proposed, gated development sequence.
- [Governance and continuity](docs/governance-and-continuity.md) — artifact authority, GACP, and
  acceptance gates.

The [Governed Artifact Continuity Protocol (GACP)](https://github.com/blainesmith33/governed_artifact_continuity_protocol)
is used to preserve authorized handoffs, implementation evidence, and continuity between the owner,
ChatGPT, and Codex. GACP records do not replace owner decisions about product scope or acceptance.

## Development history and provenance

The `extracted_chats/` directory contains exported conversation records used to recover the
project's history and creative direction. These records are historical evidence, not a substitute
for current repository state, approved requirements, or implementation tests. Some exports may be
incomplete; consult the corresponding raw archive and Git history before relying on a particular
conversation as authoritative.

The project direction and creative objectives originated with the owner, including the supplied
wordmark artwork and review of generated results. AI-assisted tools contributed analysis, technical
proposals, implementation assistance, documentation, and iteration. The repository and its
validation evidence—not a chat summary—define what is currently present.

## Current status

AV Studio has moved beyond an empty scaffold: it has a tested particle-simulation foundation, a
working and reproducible 2D particle-wordmark proof, and validated offline video-export workflows.
The next major capabilities—general rendering, 3D creation, audio, the shared timeline, and the
creative editor—remain future governed work. No release date, complete feature set, platform parity,
or commercial model is established.
