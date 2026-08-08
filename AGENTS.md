# blAIne AV Studio agent guidance

## Governance bootstrap

This repository participates in the Governed Artifact Continuity Protocol (GACP).
Before substantive work, an agent must:

1. verify the repository identity, branch, upstream, remote, and worktree state;
2. retrieve the authoritative GACP handoff named by the owner;
3. read the GACP repository's `AGENTS.md` and governing workflow completely;
4. perform only the actions and file changes authorized by that handoff; and
5. publish substantive cross-agent results through GACP rather than relying on chat memory.

Stop when repository evidence conflicts with the handoff, validation fails, sensitive material
would be exposed, or the requested work requires an unapproved product or architecture decision.

## Initial baseline boundary

The initial repository baseline preserves the pre-existing local C++/CMake scaffold for continuity.
Its inclusion does not constitute substantive approval of the product architecture, placeholder
directories, implementation choices, names, comments, or behavior. Those remain subject to later
GACP-governed review and authorization.

Generated build outputs and machine-local state are not authoritative repository artifacts and must
remain excluded. Do not commit `build/`, CMake/Ninja generated state, compiled binaries, `.agents/`,
or `.codex/` content unless a later authoritative handoff explicitly requires a narrowly scoped
exception.

## Authority limits

Without an applicable owner-authorized GACP handoff, do not:

- make substantive architecture, product, roadmap, branding, or licensing decisions;
- implement or expand AV Studio features;
- introduce dependencies or package managers;
- publish conversation-derived design history as repository truth;
- force-push, rewrite history, delete branches, or perform destructive Git operations; or
- modify another project repository.

Keep changes scoped, preserve unrelated work, validate before publication, and record the next
genuine owner gate in the durable GACP result.
