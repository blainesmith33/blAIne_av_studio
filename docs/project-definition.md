# Candidate project definition

## Document status

This is a candidate synthesis prepared under the GACP design-history recovery authorization. It is
reviewable project definition, not an accepted architecture or implementation authorization.

## Product identity

**Classification: `recovered-approved-intent`.** blAIne AV Studio is a governed multimedia creation
and production environment, not solely a particle engine. It is intended to integrate visual
rendering and animation with first-class audio through a shared project and master timeline model.

The product direction emphasizes a data-driven creative environment. Scenes, assets, effects,
timing, and bounded engine parameters should be represented as structured project data rather than
embedded as one-off program behavior. Editor tooling and AI assistance can then operate on the same
controlled representation used by deterministic engine/runtime components.

## Intended capabilities

The recovered direction establishes the following capability areas without selecting their
implementations:

| Capability area | Candidate responsibility | Classification |
| --- | --- | --- |
| Visual creation | Compose scenes and coordinate graphics, animation, particles, shaders/materials, effects, camera, lighting, and related visual concerns as appropriate. | `recovered-approved-intent` |
| Audio production | Treat audio as native project content participating in timing, preview, and output rather than attaching it only during export. | `recovered-approved-intent` |
| Master timing | Coordinate visual, audio, and event timing through a shared timeline model. | `recovered-approved-intent` |
| Assets | Reference and organize visual and audio resources used by projects and scenes. | `recovered-approved-intent` |
| Structured projects | Express projects, scenes, effects, and controllable parameters through data and engine abstractions. | `recovered-approved-intent` |
| Assisted direction | Allow AI-assisted creative or technical direction over structured data and bounded deterministic parameters; AI does not directly own frame rendering. | `recovered-approved-intent` |
| Preview and delivery | Support cross-platform preview, export, or deployment contexts such as Steam Deck, desktop Linux, web, TV/Fire TV, OBS, Android, and video where later approved and technically supported. | `recovered-approved-intent` |
| Reusable runtime | Separate the studio product from reusable engine/runtime components where that boundary proves useful. | `recovered-approved-intent`; exact boundary is `proposed-structure` |
| Governed continuity | Use GACP as the durable backend for approved artifacts and inter-agent continuity. | `recovered-approved-intent` |

The table describes intended responsibility areas, not a commitment that every named concern will
become an independent module or a first-release feature.

## Development and deployment context

**Classification: `recovered-approved-intent`.** Steam Deck is the primary development machine.
Desktop Linux and the other named platforms are candidate compute, test, preview, client, export, or
deployment contexts—not commitments to simultaneous support or identical product experiences.

**Classification: `proposed-structure`.** Platform work should be described by role before a target
is committed:

- development host;
- optional compute or test host;
- interactive preview/runtime target;
- capture or broadcast integration target;
- packaged application target; or
- rendered media output.

This classification prevents a mention of a platform from silently becoming a delivery promise.

## Current repository state

**Classification: `continuity-baseline`.** The repository contains a C++20 project built with CMake,
a static library named `blaine_av`, and a minimal `blaine-studio` executable. The executable prints a
startup banner and initialization message. Version `0.0.1` and existing names are preserved baseline
facts, not evidence that the language, build system, library shape, product naming, or behavior has
received substantive architectural approval.

No functional multimedia subsystem is represented in the tracked source today.

## Product boundaries for this phase

The following are explicitly outside this candidate-definition phase:

- feature implementation or source refactoring;
- dependency or package-manager introduction;
- selection of graphics API, audio backend, shader language, file formats, editor toolkit, or
  plugin model;
- selection of licensing, packaging, or CI/CD policy;
- promises about feature completeness or platform parity;
- publication of raw/private conversation history; and
- treating candidate documents as accepted before owner review.

## Open decisions

**Classification: `open-decision`.** Later governed decisions must determine:

- detailed graphics and compute APIs;
- exact audio architecture and backend;
- canonical project, scene, asset, and interchange formats;
- clock, timebase, synchronization, seeking, and determinism rules;
- shader language and material/effect representation;
- editor UI toolkit and interaction design;
- plugin or extension policy;
- target-specific scope and priority;
- recording, mixing, automation, analysis, physics, compositing, and networking scope;
- third-party libraries and dependency policy;
- license, packaging, release, and CI/CD policy; and
- the first feature implementation slice and its acceptance tests.

No choice in this list is implied by the current scaffold or by common media-software practice.
