# Candidate governed roadmap

## Status

This roadmap is `proposed-structure`: it sequences owner gates around recovered intent without
authorizing implementation, dates, dependencies, or delivery commitments.

## Phase 0 — candidate definition (current)

Recover and classify project intent; document product identity, subsystem responsibilities,
audio-visual timing, governance, scope boundaries, and open decisions. The output remains a candidate
on a review branch.

**Exit gate:** owner substantively accepts, revises, or rejects the candidate project definition and
architecture. Merge to `main` requires separate authorization.

## Phase 1 — decision framing and first slice authorization

Prepare bounded decision records for only the choices required by a first implementation slice.
Candidate topics include project/time representation, minimal rendering and audio responsibilities,
development-host constraints, validation strategy, and any dependency or licensing implications.

**Exit gate:** owner approves a separately scoped implementation handoff, including exact paths,
technical choices, tests, exclusions, and publication controls.

## Phase 2 — minimal deterministic project/timeline proof

**Not authorized by this document.** A possible first implementation phase would prove the smallest
accepted structured project and shared-time boundary without claiming a production editor or complete
media engine. Its contents and success criteria must be set by the Phase 1 handoff.

**Exit gate:** technical validation plus owner acceptance of the bounded proof and its implications
for subsequent architecture.

## Phase 3 — governed subsystem increments

**Not authorized by this document.** Add independently reviewable slices for visual, audio, asset,
timeline, editor, preview, export, or AI-assistance responsibilities only as separately approved.
Platform targets should be prioritized by explicit role and evidence rather than treated as a single
all-platform commitment.

**Exit gate:** each increment has its own acceptance evidence and does not silently establish later
scope.

## Phase 4 — productization and target delivery

**Not authorized by this document.** Packaging, distribution, platform-specific clients, broadcast
integration, rendered output, CI/CD, release policy, and license decisions require their own approved
scope and readiness evidence.

## Roadmap rules

- Steam Deck remains the primary development context (`recovered-approved-intent`).
- The current C++20/CMake scaffold remains a `continuity-baseline`, not a locked technology plan.
- No phase begins merely because it appears in this roadmap.
- Open decisions are resolved only through explicit governed acceptance.
- Feature, platform, and dependency scope must not expand by implication.
- GACP receipts preserve continuity between agents but do not substitute for product acceptance.
