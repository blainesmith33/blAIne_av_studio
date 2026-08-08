# Candidate architecture

## Status and interpretation

This document organizes recovered intent into reviewable responsibility boundaries. The need for the
capability areas is `recovered-approved-intent`; the particular decomposition below is
`proposed-structure` unless stated otherwise. Component names do not require separate libraries,
processes, directories, or public APIs.

## Architectural principles

| Principle | Classification | Meaning |
| --- | --- | --- |
| Shared audio-visual project | `recovered-approved-intent` | Visuals, audio, assets, events, and timing belong to one coherent project model. |
| Audio is first-class | `recovered-approved-intent` | Audio participates in editing, timing, preview, and output rather than appearing only at export. |
| Data-driven behavior | `recovered-approved-intent` | Projects and effects use structured data plus bounded engine abstractions instead of one-off hardcoded behavior. |
| Deterministic engine authority | `recovered-approved-intent` | Runtime systems execute approved project state and parameters; AI assistance does not directly own frame rendering. |
| Studio/runtime separation where useful | `recovered-approved-intent` | Authoring experience and reusable execution components may have distinct responsibilities. |
| Explicit subsystem boundaries | `proposed-structure` | Responsibilities below provide a vocabulary for review and later interface design. |

## Candidate subsystem responsibilities

| Subsystem | Intended responsibility | Current status |
| --- | --- | --- |
| Core/runtime foundation | Lifecycle, shared execution context, deterministic state transitions, and common runtime services needed by approved subsystems. | `proposed-structure`; a minimal startup library exists as `continuity-baseline` |
| Rendering/graphics | Turn approved visual scene state into frames and expose bounded rendering parameters. | `recovered-approved-intent`; implementation is open |
| Animation/motion | Represent and evaluate time-varying visual state. | `recovered-approved-intent`; model is open |
| Particle system | Represent and evaluate particle-based visual behavior within scene and timeline control. | `recovered-approved-intent`; design is open |
| Shaders/materials/effects | Describe programmable or parameterized visual appearance and effects without selecting a shader language or API. | `recovered-approved-intent`; representation is open |
| Scene/project representation | Hold structured composition, references, parameters, and relationships for a production. | `recovered-approved-intent`; schema and persistence are open |
| Asset management | Identify, reference, organize, and resolve visual and audio resources. | `recovered-approved-intent`; storage and import policy are open |
| Audio engine | Evaluate native audio project content in synchronization with shared time and approved output paths. | `recovered-approved-intent`; backend and detailed feature scope are open |
| Master timeline/synchronization | Provide shared temporal coordination for visuals, audio, and events. | `recovered-approved-intent`; timebase and clock rules are open |
| Editor/studio UI | Let creators inspect and modify structured project state through tools built on bounded engine interfaces. | `recovered-approved-intent`; toolkit and workflows are open |
| Preview/runtime targets | Execute or present approved project state in development and target-specific contexts. | `recovered-approved-intent`; per-target commitments are open |
| Export/deployment | Transform an approved project into target-appropriate artifacts or streams. | `recovered-approved-intent`; formats and packaging are open |
| AI director/assistant | Propose or apply governed changes to structured project data and deterministic parameters within explicit limits. | `recovered-approved-intent`; model/provider and permissions are open |
| Governance/continuity integration | Connect approved artifacts, decisions, handoffs, validation evidence, and results through GACP. | `recovered-approved-intent`; product-facing integration is open |

Physics, lighting, camera, and compositing are recovered visual concerns, but their exact ownership and
release scope remain `open-decision` rather than assumed modules.

## Candidate dependency direction

**Classification: `proposed-structure`.** Later interface design should preserve these conceptual
constraints:

1. Structured project state describes creative intent and references assets.
2. The master timeline supplies or coordinates temporal state for visual, audio, and event
   evaluation.
3. Runtime subsystems consume validated project state and bounded parameters.
4. The studio UI and AI assistant propose controlled changes through project/engine abstractions.
5. Preview and export paths consume runtime results without becoming the authority for project data.
6. GACP records accepted definitions, decisions, and cross-agent results; it does not replace the
   runtime's media-processing responsibilities.

These are responsibility rules, not a selected in-memory graph, process topology, or serialization
format.

## Interfaces intentionally not designed

**Classification: `open-decision`.** This phase does not define ABI/API surfaces, threading,
ownership, scheduling, memory models, render graphs, audio graphs, update rates, process boundaries,
network protocols, error handling, persistence schemas, or plugin contracts. It also does not decide
whether a subsystem is compiled into the existing static library or placed elsewhere.

## Relationship to the current scaffold

The tracked `engine/` library and `apps/studio/` executable are `continuity-baseline`. Their broad
shape is compatible with discussing studio/runtime responsibility separation, but it does not prove
that this decomposition, a static-library boundary, or the existing source layout is accepted.
