# HD `blAIne` / `Home Platform` artwork particle revision

## Status and exact source provenance

This governed revision candidate replaces the prior 369-by-121 single-line artwork with the exact
owner-downloaded two-line composition. It is evidence for owner visual review, not an accepted
renderer or merged feature.

- Owner source: `/home/deck/Downloads/ChatGPT Image Aug 8, 2026, 02_21_28 PM.png`
- Repository copy: `apps/wordmark-demo/assets/blaine-wordmark-source.png`
- Source characteristics: 911,433 bytes, PNG, 1672 by 941, 8-bit RGB
- Decoded characteristics: 1,573,352 RGBA pixels, all with alpha 255
- SHA-256: `36f72f7ff66d717987452083970deede81d1441411ebb09dee898e6f24266f66`
- Publication authority: bounded governed use under GACP handoff
  `dba641313b88ae374ba2db9c16b8c1f061572f84`; no broader rights claim is made

The tracked PNG is byte-identical to the exact owner file. Visual inspection confirms the intended
stylized `blAIne` primary line and `Home Platform` secondary line on a dark charcoal background,
with pale outer lettering and cyan/blue `AI` treatment.

## Deterministic extraction and density

The source is fully opaque. The decoder averages its four corner pixels to RGBA `(2, 3, 5, 255)`.
A meaningful visible artwork pixel has alpha at least 16 and a maximum RGB-channel distance greater
than 16 from that sampled background. This retains the complete primary and secondary lettering and
bounded blue glow without emitting the subtle background texture as a field of particles.

- `literal`: one target at the exact center of every meaningful source pixel, preserving its actual
  RGBA. This produces 120,397 particles: 110,646 in the primary-line region and 9,751 in the
  `Home Platform` region. Of the total, 57,044 source pixels receive cyan-region classification.
- `adaptive`: one target per occupied 2-by-2 source block. The strongest-background-contrast actual
  source pixel wins with row-major tie breaking, preserving its coordinate and RGBA. This produces
  31,282 particles, including 14,521 cyan-region targets.

Both modes use normalized source coordinates. Placement fits 90 percent of the actual drawable or
capture surface while preserving the 1672:941 aspect ratio, centering both lines, and avoiding
clipping. The default fullscreen-desktop window uses the Steam Deck's native 1280-by-800 drawable.
`F11` switches to a resizable window, and the renderer re-queries the framebuffer every frame. An
off-screen target provides deterministic 1920-by-1080 output without changing artwork proportions.

## Bounded implementation

The existing particle core owns count, age, lifecycle, and restart state. A stable seed assigns
normalized edge starts and curved four-second assembly motion. The assembled composition holds until
restart or exit. `R` or Space replays the same motion; `F11` toggles fullscreen; Escape, `Q`, or
closing the window exits.

A generated antialiased circle texture and `SDL_RenderGeometry` batch all cyan halos in one
submission and all particles in a second submission. Background clearing now uses the source-derived
four-corner average. Source color and opacity remain authoritative; cyan halo alpha stays capped at
24 and radius at 2.9 times particle radius.

This slice does not add a general renderer, GPU simulation, shader system, 3D, editor, timeline,
audio, audio reactivity, project I/O, AI, export, deployment, networking, asset-library architecture,
or new particle-material behavior.

## Dependencies and licenses

The dependency set is unchanged and uses installed components only:

- SteamOS `sdl2-compat` 2.32.56-2, Zlib license;
- `libpng` 1.6.58, libpng-2.0 license;
- zlib 1.3.1 as libpng's existing dependency.

Nothing is vendored and no operating-system package is installed or changed.

## Build, launch, and capture

```sh
cmake -S . -B build/wordmark -G Ninja -DBUILD_TESTING=ON
cmake --build build/wordmark --parallel
ctest --test-dir build/wordmark --output-on-failure

./build/wordmark/apps/wordmark-demo/blaine-wordmark-demo --mode literal
./build/wordmark/apps/wordmark-demo/blaine-wordmark-demo --mode adaptive

./build/wordmark/apps/wordmark-demo/blaine-wordmark-demo \
  --mode literal --capture home-platform-1080p.bmp --capture-size 1920x1080
```

`--capture` saves the assembled framebuffer after a one-second hold. `--capture-size` accepts
positive sizes through 7680 by 4320 and renders through the same deterministic off-screen path.

## Review evidence and observed Deck behavior

- [Literal mode at native 1280×800](evidence/wordmark-home-platform-literal-1280x800.png)
- [Literal mode at 1920×1080](evidence/wordmark-home-platform-literal-1920x1080.png)

The native literal run rendered 120,397 particles with two particle draw submissions on the actual
1280-by-800 Deck drawable. Its five-second capture run measured 24.120 ms average and 124.854 ms
maximum observed frame interval; the maximum includes startup/capture work. The 1080p capture run
measured 23.758 ms average and 63.093 ms maximum while the interactive window remained native size.
Literal mode was therefore the highest-fidelity practical real-time review mode for this slice.

Both images were inspected for complete `blAIne` / `Home Platform` wording, recognizable source
typography, correct spacing and capitalization, source-derived pale/cyan colors, bounded glow,
unchanged proportions, and absence of clipping or coarse-grid loss at normal viewing size. These
findings are execution evidence only; final visual acceptance and any merge remain owner gates.
