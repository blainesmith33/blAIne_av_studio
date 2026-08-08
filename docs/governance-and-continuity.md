# Governance and continuity

## Role of GACP

**Classification: `recovered-approved-intent`.** The Governed Artifact Continuity Protocol (GACP) is
the durable backend mechanism for approved artifacts and inter-agent work associated with blAIne AV
Studio. Git artifacts—not conversation memory—carry substantive handoffs, authority, validation
evidence, and results between cooperating agents.

GACP governs continuity and authorization. It does not silently decide AV Studio product substance,
perform media-runtime responsibilities, or make a candidate document authoritative without the
applicable owner gate.

## Authority states

**Classification: `proposed-structure`.** AV Studio work should distinguish these states:

1. **Continuity evidence** records what exists or existed without endorsing its design.
2. **Candidate definition** organizes recovered or proposed intent for review.
3. **Accepted definition** is a specific candidate version substantively approved by the owner and
   integrated through an authorized workflow.
4. **Implementation authorization** permits a bounded change set with explicit validation and
   publication controls.
5. **Implemented evidence** records what was actually changed and validated; it is not automatically
   product acceptance.
6. **Substantive acceptance** records the owner's decision about a specific result.

These labels organize governance; GACP remains the authority for its actual artifact classes and
workflow rules.

## Current classification

- The repository commit from which this branch began is an accepted continuity baseline.
- The existing C++20/CMake scaffold is `continuity-baseline`, not an accepted architecture.
- The product themes identified in these documents are `recovered-approved-intent` under the
  authoritative recovery handoff.
- The decomposition, vocabulary, dependency direction, roadmap sequence, and authority-state model
  introduced by these documents are `proposed-structure`.
- Detailed technology, format, feature, platform, dependency, licensing, packaging, and release
  choices remain `open-decision`.
- All documents on this branch remain candidates pending owner substantive acceptance.

## Required continuity record

Substantive cross-agent work should be reconstructable from durable Git evidence identifying:

- the owner-authorized handoff and bounded scope;
- repository identity, baseline, branch, and upstream evidence;
- exact changed files and classifications;
- validation and publication results;
- exceptions or unresolved ambiguity; and
- the next genuine owner gate.

Raw private conversations, secrets, machine-local paths, generated build state, and agent-local state
must not be published as project truth.

## Change gates

The following remain owner gates unless a future authoritative handoff expressly grants a bounded
authorization:

- accepting or revising this project definition and candidate architecture;
- merging candidate documentation into `main`;
- choosing implementation technologies, dependencies, or a license;
- authorizing a feature or architecture implementation phase;
- expanding target-platform or product scope;
- accepting an exception, ambiguity, or failed validation; and
- destructive Git actions or protected-branch publication.

## Relationship to project artifacts

Project and scene data are intended to be structured and governable
(`recovered-approved-intent`), but the distinction between production project history and GACP
governance history is `open-decision`. A future design must determine what provenance belongs inside
creative project data, what belongs only in Git/GACP, and how sensitive or local material stays out
of public artifacts.
