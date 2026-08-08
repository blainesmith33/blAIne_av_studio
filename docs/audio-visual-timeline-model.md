# Candidate audio-visual timeline model

## Purpose and status

A shared/master timeline coordinating visual, audio, and event timing is
`recovered-approved-intent`. This document gives that intent a reviewable vocabulary. The vocabulary
is `proposed-structure`; it is not a file format, runtime algorithm, or implemented engine design.

## First-class audio

Audio is native project content. It must be able to participate in the same temporal composition as
visual animation, particles, effects, scene changes, and events. It is not modeled as an unrelated
file attached only during final export.

Playback, track/mix concepts, automation, recording, effects, analysis, and synchronization are
candidate audio concerns present in recovered direction. Their detailed inclusion, priority, and
behavior remain `open-decision`; this phase does not promise each capability.

## Candidate conceptual model

| Concept | Candidate role | Classification |
| --- | --- | --- |
| Project | Governing container for structured scene, asset, timeline, and output references. | `proposed-structure` |
| Master timeline | Shared temporal context coordinating visual, audio, and event evaluation. | `recovered-approved-intent`; exact model is `open-decision` |
| Timed item | A bounded reference to content, state, or an event associated with time. | `proposed-structure` |
| Track or lane | An optional organizational view of related timed items; not yet a required storage primitive. | `proposed-structure` |
| Parameter automation | Time-varying changes to bounded deterministic parameters. | candidate concern; semantics are `open-decision` |
| Asset reference | A project-level reference to visual or audio source material. | `recovered-approved-intent`; identity rules are `open-decision` |
| Evaluation result | Visual, audio, or event state produced for a requested temporal context. | `proposed-structure` |

## Candidate evaluation boundary

**Classification: `proposed-structure`.** A future accepted model should make it possible to:

1. resolve a project and its asset references;
2. request or advance a temporal position through an explicit timing authority;
3. evaluate relevant visual, audio, and event state;
4. pass bounded state to deterministic runtime subsystems; and
5. present, capture, stream, or export the resulting media through target-specific paths.

The sequence identifies responsibilities only. It does not choose pull versus push evaluation,
real-time versus offline scheduling, threads, buffers, sample/frame alignment, or failure policy.

## AI and editor interaction

**Classification: `recovered-approved-intent`.** Editor tooling and AI assistance operate over
structured project data and bounded parameters. AI may assist creative and technical direction, but
does not directly own rendering frames or bypass deterministic runtime controls.

**Classification: `proposed-structure`.** Changes proposed by either interface should be expressed in
a form that can be inspected, validated, reproduced, and governed before becoming accepted project
state. The exact transaction, undo, provenance, and approval mechanisms are `open-decision`.

## Open timing decisions

The following remain explicitly unresolved:

- canonical time representation and precision;
- master clock ownership and clock-source switching;
- frame rate, audio sample rate, and variable-rate relationships;
- seeking, scrubbing, looping, preroll, and discontinuity semantics;
- latency accounting and audio/video synchronization tolerances;
- live-input and recording behavior;
- deterministic replay expectations across platforms;
- offline versus real-time evaluation differences;
- event ordering at equal timestamps;
- automation interpolation and conflict rules;
- timeline nesting, scene transitions, and compositing semantics; and
- serialization and interchange formats.

None of these decisions may be inferred from the existing C++/CMake scaffold.
