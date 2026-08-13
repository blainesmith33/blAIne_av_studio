# blAIne AV Studio

> Candidate project definition for owner review. This documentation is not yet an accepted
> architecture or authorization to implement features.

blAIne AV Studio is a governed multimedia creation and production environment intended to bring
visual rendering, animation, and audio together under a shared project and timeline model. Its
creative tools are intended to operate on structured project data and bounded engine parameters so
that editor workflows, deterministic runtime behavior, and AI assistance can share the same source
material.

The repository currently contains an accepted continuity baseline: a minimal C++20/CMake static
library and studio executable. That scaffold preserves earlier work, but does not establish approval
of its product architecture, implementation choices, names, or behavior.

## Candidate documentation

- [Project definition](docs/project-definition.md) — product identity, users, boundaries, context,
  and provenance classifications.
- [Architecture](docs/architecture.md) — candidate subsystem responsibilities and boundaries.
- [Audio-visual timeline model](docs/audio-visual-timeline-model.md) — shared timing concepts and
  unresolved synchronization decisions.
- [Roadmap](docs/roadmap.md) — gated definition and implementation sequence.
- [Governance and continuity](docs/governance-and-continuity.md) — artifact authority, GACP role,
  and acceptance gates.

## Status and scope

These documents recover and organize owner-approved direction as a reviewable candidate. They use
four provenance classes:

- `recovered-approved-intent`: supported by the owner-authorized recovery handoff;
- `continuity-baseline`: present in the accepted scaffold without substantive endorsement;
- `proposed-structure`: organization introduced for owner review;
- `open-decision`: deliberately unresolved and requiring later approval.

No renderer, audio backend, timeline engine, editor, AI integration, export pipeline, or deployment
target is implemented by this documentation phase. No third-party dependency or license is selected.

## Governed implementation slices

- [Particle-core foundation](docs/particle-core.md) — a CPU-only deterministic particle simulation
  boundary, currently proposed on its governed implementation branch for owner review.
- [Website-derived `blAIne` / `Home Platform` artwork revision](docs/wordmark-particle-proof.md) —
  literal and adaptive deterministic particle assembly derived from the original local website,
  with an exact source-composite convergence for smooth settled contours.
- [Governed wordmark history export](docs/wordmark-history-export.md) — reproducible offline
  1920×1080 H.264 exports of every preserved runnable wordmark revision.
- [Luminance-corrected preferred wordmark export](docs/wordmark-preferred-export.md) — the
  deterministic 7.5-second preferred master candidate with continuous formation, a three-second
  settled hold, and a validated fade to black.
