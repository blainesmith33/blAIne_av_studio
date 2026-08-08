# Visible `blAIne` wordmark particle proof

## Status and asset provenance

This is a governed proof for owner visual review, not an accepted renderer or editor feature. The
original selected raster was not available as a repository/workspace asset during implementation.
The checked-in `apps/wordmark-demo/assets/blaine-wordmark.mask` is therefore **provisional**, not a
pixel-exact reproduction. It encodes the exact text/capitalization `blAIne`, with pale `bl` and `ne`
cells marked `#` and cyan `AI` cells marked `@`.

## Bounded implementation

The demo loads the repository-native mask, expands each occupied cell into a deterministic 3-by-3
particle group, and assigns 774 targets using a stable fixed seed. The existing particle core owns
particle count, age, restart, and fixed-step lifecycle. A demo-specific CPU model converts that state
and the assigned targets into screen-space draw data over a four-second eased assembly, followed by
an indefinite hold.

SDL2 provides only the window, event loop, blend-capable 2D surface, and basic circle drawing. Cyan
`AI` particles receive a restrained translucent halo; surrounding letters use pale gray particles.
`R` or Space restarts the exact same seeded motion. Escape or `Q` exits.

This slice does not introduce a general rendering abstraction, direct graphics API selection,
shaders, GPU particle simulation, 3D rendering, editor controls, audio, timeline, project I/O, AI,
export, deployment, or networking.

## Rendering dependency and license

The proof uses the system-provided SDL2-compatible interface already present on SteamOS and the
installed Freedesktop SDK. Validation used SDL2 development interface 2.32.70 and the SteamOS
`sdl2-compat` 2.32.56 runtime, which uses SDL3 underneath. Both `sdl2-compat` and SDL use the Zlib
license. Nothing is vendored and no operating-system package is installed or changed.

Set `BLAINE_BUILD_WORDMARK_DEMO=OFF` when configuring if only the non-windowed engine and model tests
are needed without SDL2 development files.

## Build and launch

With CMake, Ninja, a C++20 compiler, and SDL2 development metadata available:

```sh
cmake -S . -B build/wordmark -G Ninja -DBUILD_TESTING=ON
cmake --build build/wordmark --parallel
ctest --test-dir build/wordmark --output-on-failure
./build/wordmark/apps/wordmark-demo/blaine-wordmark-demo
```

For automated evidence capture, pass `--capture path/to/screenshot.bmp`; the visible window runs the
same animation, saves the assembled framebuffer after a one-second hold, and exits cleanly.

## Evidence

The validated assembled-state screenshot is checked in at
[`docs/evidence/wordmark-particle-proof.png`](evidence/wordmark-particle-proof.png). It is runtime
evidence for owner review, not self-acceptance of recognizability or final brand fidelity.
