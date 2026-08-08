# HD image-derived `blAIne` wordmark particle revision

## Status and source provenance

This is a governed revision candidate for owner visual review, not an accepted renderer or merged
feature. It replaces the provisional 35-by-7 mask on this revision branch with the exact
owner-provided artwork copied to
`apps/wordmark-demo/assets/blaine-wordmark-source.png`.

- Owner source: `/home/deck/Pictures/Screenshots/blAIne.png`
- Repository copy: 24,695 bytes, PNG, 369 by 121, 8-bit RGBA
- SHA-256: `f3bf3f482783e691ebda84f5311fa6636f810fd4a64b3831439f08fab3320330`
- Publication authority: bounded governed use in this revision under GACP handoff
  `d718a4c4060c6bab735162ec12fc15a5eec826cd`; no broader rights claim is made

The PNG is fully opaque, including its dark background. The decoder therefore samples the four
corner pixels, averages them to RGBA `(16, 20, 25, 255)`, and defines a meaningful visible artwork
pixel as alpha at least 16 with a maximum RGB-channel distance greater than 16 from that background.
This deterministic rule retains antialiased contours and the bounded blue halo while excluding the
opaque screenshot background.

## Density modes

- `literal`: one target for every meaningful visible source pixel. This produces 12,369 particles.
  Each target retains the source pixel's exact center coordinate and RGBA value.
- `adaptive`: one target for each occupied 2-by-2 source block. The strongest-background-contrast
  pixel wins deterministically, retaining an actual source coordinate and RGBA value. This produces
  3,265 particles.

Both modes use normalized source coordinates. Placement fits 90 percent of the actual drawable or
capture surface while preserving the 369:121 aspect ratio, centering the complete artwork, and
avoiding clipping. The default fullscreen-desktop window uses the Steam Deck's native 1280 by 800
drawable. `F11` switches to a resizable window, and the renderer re-queries the actual framebuffer
every frame. An off-screen render target provides deterministic output through at least 1920 by 1080
independently of the physical display size.

## Bounded implementation

The existing particle core still owns count, age, lifecycle, and restart state. A stable seed assigns
normalized edge starts and curved four-second assembly motion. The assembled state holds until
restart or exit. `R` or Space replays the same motion; `F11` toggles fullscreen; Escape, `Q`, or
closing the window exits.

A generated antialiased circle texture and `SDL_RenderGeometry` draw all cyan halos in one batch and
all particles in one batch. The scene therefore uses two particle draw submissions per frame rather
than one heavyweight submission per particle. Cyan classification derives from source color; halo
alpha is capped at 24 and radius at 2.9 times the particle radius to preserve legibility.

This slice does not add a general renderer abstraction, GPU simulation, shader system, 3D, editor,
audio, timeline, project I/O, AI, export, deployment, networking, or asset-library architecture.

## Dependencies and licenses

The implementation uses existing system and SDK components only:

- SteamOS `sdl2-compat` 2.32.56-2, Zlib license, for the window, input, render target, batched geometry,
  and framebuffer readback;
- `libpng` 1.6.58, libpng-2.0 license, for deterministic RGBA decoding through its simplified API;
- zlib 1.3.1 as libpng's existing system dependency.

Nothing is vendored and no operating-system package is installed or changed.

## Build, launch, and capture

```sh
cmake -S . -B build/wordmark -G Ninja -DBUILD_TESTING=ON
cmake --build build/wordmark --parallel
ctest --test-dir build/wordmark --output-on-failure

./build/wordmark/apps/wordmark-demo/blaine-wordmark-demo --mode literal
./build/wordmark/apps/wordmark-demo/blaine-wordmark-demo --mode adaptive

./build/wordmark/apps/wordmark-demo/blaine-wordmark-demo \
  --mode literal --capture literal-1080p.bmp --capture-size 1920x1080
```

`--capture` saves an assembled BMP after a one-second hold. `--capture-size` accepts positive sizes
up to 7680 by 4320 and renders through an off-screen target without changing artwork proportions.

## Review evidence

- [Literal mode at native 1280×800](evidence/wordmark-hd-literal-1280x800.png)
- [Adaptive mode at native 1280×800](evidence/wordmark-hd-adaptive-1280x800.png)
- [Literal mode at 1920×1080](evidence/wordmark-hd-literal-1920x1080.png)

These captures are runtime evidence, not self-acceptance of recognizability or brand fidelity. Final
visual acceptance and any merge into `main` remain separate owner gates. The earlier dot-matrix proof
remains preserved on its original governed branch.

On the Steam Deck's native 1280-by-800 drawable, the captured five-second runs measured 11.043 ms
average / 14.230 ms maximum frame interval in adaptive mode and 11.235 ms average / 22.816 ms maximum
in literal mode. Both used two particle draw submissions per frame and exited cleanly. These are
bounded observations from the review runs, not a general performance guarantee or a claim of 4K
real-time readiness.
