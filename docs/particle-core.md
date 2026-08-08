# Particle-core foundation

## Status and boundary

This governed implementation slice provides a non-rendering CPU particle core for owner review. It
does not select or implement a graphics API, shaders, GPU compute, rendering, editor UI, audio,
timeline, AI, assets, export, deployment, or networking.

The public engine-facing API is declared in
`engine/include/blaine/particles/particle_system.hpp`. It exposes particle state, emitter
configuration, manual spawn, fixed-step update, capacity-aware lifetime management, clear, count,
and read-only particle access.

## Implemented deterministic behavior

- A spawned particle copies the emitter's configured initial position, velocity, acceleration, and
  positive lifetime; its age always starts at zero.
- An update accepts a finite, non-negative timestep in seconds.
- Position follows constant-acceleration kinematics for each update:
  `position += velocity * dt + 0.5 * acceleration * dt * dt`.
- Velocity follows `velocity += acceleration * dt`, then age advances by `dt`.
- A particle expires when its age is greater than or equal to its lifetime.
- Emission accumulates `particles_per_second * dt`; each complete accumulated particle is spawned at
  the end of the update in stable insertion order.
- Requests beyond `max_particles` are deterministically dropped for that update.
- `clear()` removes all particles and resets the fractional emission accumulator.
- Invalid non-finite vectors, lifetime, rate, or timestep inputs are rejected.

## Tests

The dependency-free `blaine-particle-tests` executable verifies deterministic initial spawn state,
constant-acceleration fixed-step integration, lifetime expiry, reproducible emitter count/state, and
capacity enforcement, plus negative-timestep rejection. CTest registers it as `particle-core` when
`BUILD_TESTING` is enabled.

## Intentionally open

Rendering data upload, graphics APIs, coordinate conventions, random distributions, emission shapes,
bursts, per-particle customization, time-source ownership, multithreading, GPU execution,
serialization, and editor-facing controls remain future governed decisions. This slice's vector and
container representation does not approve an ABI or persistence format.
