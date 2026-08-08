# Website-derived `blAIne` / `Home Platform` particle revision

## Status and authoritative provenance

This governed revision candidate replaces the rejected generated-font artwork with the original
wordmark treatment from the owner's local `blaineai.me` website. It is evidence for owner visual
review, not an accepted renderer or merged feature.

- Website repository: read-only local checkout at
  `/run/media/deck/blAIne-476GB-SAM/blAIne/repositories/website/blaineai.me`, commit
  `b761f1bfc8a27f2b137a579fabade3eac82a975a` on `main` tracking `origin/main`
- Authoritative markup: `site/index.html` selector `.splash-wordmark`, exact content
  `bl<span>AI</span>ne`; SHA-256
  `80c2049704920fef59dccae339a5ae57def2250ab867b59195953628942f4106`
- Authoritative CSS: `site/styles.css` body font stack, variables `--bg`, `--text-strong`, and
  `--accent`, plus `.splash-wordmark` and `.splash-wordmark span`; SHA-256
  `e41963ff01ec1416b9aaa36434914bc896354d473fcc25d409429f79945ec0e7`
- Primary treatment: weight 720, tracking `-0.065em`, line height 0.95, pale `#f5f8fa` outer
  letters, cyan `#4fc3ff` `AI`, and the website's 1-rem and 3-rem cyan glow layers
- Resolved website family: `Noto Sans`, because `Inter` is not locally installed and the website
  stack falls through `ui-sans-serif`/`system-ui`; the installed Bold and Medium files have
  SHA-256 values `1df075a380fc7cb898acf64c1f7b3b4dd780de3caa860178bf929de35817a913`
  and `635d93d1131d791f2576de90b3bb0f7cdf61929906e8420a61b5f7f8e76420bb`
- Subtitle treatment: exact `Home Platform`, centered and derived from the website's `h3`
  secondary typography: weight 590, tracking `-0.018em`, line height 1.1, and `--text-strong`
- Source checkout observation: two pre-existing untracked planning files and no tracked changes;
  the checkout, index, branch, and files were not modified by this operation

The lossless master was rendered directly at 3840 by 2160 in Google Chrome 151.0.7922.108 from a
standalone component containing those exact website declarations. A root-size scale preserves the
website's rem-based type/glow proportions while filling a 4K canvas; no raster input, upscaling,
font guessing, redraw, or image generation was used.

- Repository master: `apps/wordmark-demo/assets/blaine-wordmark-source.png`
- Characteristics: 240,356 bytes, PNG, 3840 by 2160, 8-bit RGB, fully opaque
- Decoded characteristics: 8,294,400 RGBA pixels, all with alpha 255
- SHA-256: `d7938109c90f7c8f5fb74b9b5f6637068f03c39e3889b1ad76c3293211f49048`
- Publication authority: bounded governed use under GACP handoff
  `9175f3a9b32ab2b22635ea4c7316c53bf977765c`; no broader rights claim is made

## Deterministic extraction and density

The decoder averages the four corner pixels to RGBA `(5, 8, 12, 255)`. A meaningful visible
artwork pixel has alpha at least 16 and a maximum RGB-channel distance greater than 16 from that
sampled website background. This retains both lines and the bounded website glow without emitting
the dark canvas as particles.

- `literal`: one target at the exact center of every meaningful source pixel, preserving its RGBA.
  This produces 981,222 particles: 958,713 in the primary-line region and 22,509 in the
  `Home Platform` region. Of the total, 471,288 receive cyan-region classification.
- `adaptive`: one target per occupied 2-by-2 source block. The strongest-background-contrast
  source pixel wins with row-major tie breaking, preserving its coordinate and RGBA. This produces
  247,142 particles, including 118,242 cyan-region targets, 241,126 primary-line targets, and
  6,016 subtitle targets.

Both modes use normalized source coordinates. Placement fits 90 percent of each drawable or
capture surface, preserves the master's 16:9 aspect ratio, centers the complete lockup, and avoids
clipping. The default fullscreen-desktop window uses the Deck's native 1280-by-800 drawable. `F11`
switches to a resizable window; the renderer re-queries the framebuffer every frame. An off-screen
target provides deterministic 1920-by-1080 output from the same master.

## Bounded implementation

The existing particle core still owns count, age, lifecycle, and restart state. A stable seed
assigns normalized edge starts and curved four-second assembly motion. `R` or Space replays the
same motion; `F11` toggles fullscreen; Escape, `Q`, or closing the window exits.

A generated antialiased circle texture and `SDL_RenderGeometry` retain two total particle draw
submissions: all cyan halos in one and all particles in the other. Background clearing remains
source-derived. Source color and opacity remain authoritative; cyan halo alpha remains capped at 24
and radius at 2.9 times particle radius. No particle behavior or dependency changed.

This slice does not add a general renderer, GPU simulation, shaders, 3D, editor, timeline, audio,
audio reactivity, project I/O, AI, export, deployment, networking, asset-library architecture,
sand, wind, smoke, turbulence, or dispersal.

## Dependencies, build, and capture

The installed dependency set is unchanged: SteamOS `sdl2-compat` 2.32.56-2 (Zlib license),
`libpng` 1.6.58 (libpng-2.0), and zlib 1.3.1. Nothing is vendored or installed.

```sh
cmake -S . -B build/wordmark -G Ninja -DBUILD_TESTING=ON
cmake --build build/wordmark --parallel
ctest --test-dir build/wordmark --output-on-failure

./build/wordmark/apps/wordmark-demo/blaine-wordmark-demo --mode literal
./build/wordmark/apps/wordmark-demo/blaine-wordmark-demo --mode adaptive

./build/wordmark/apps/wordmark-demo/blaine-wordmark-demo \
  --mode adaptive --capture website-brand-1080p.bmp --capture-size 1920x1080
```

`--capture` saves the assembled framebuffer after a one-second hold. `--capture-size` accepts
positive sizes through 7680 by 4320 and uses the same deterministic off-screen path.

## Review evidence and observed Deck behavior

- [Adaptive mode at native 1280×800](evidence/wordmark-website-brand-adaptive-1280x800.png),
  SHA-256 `c43c7773aac485221441c87c4d1c7b91e0e353a219fccac88acc8017d97305ca`
- [Adaptive mode at 1920×1080](evidence/wordmark-website-brand-adaptive-1920x1080.png),
  SHA-256 `3510c912e2916ee44570884d498765325543f29544c9e6441775bfd9c5b48431`

The native adaptive run rendered 247,142 particles with two draw submissions on the actual
1280-by-800 Deck drawable. Two five-second runs measured 49.506/137.144 ms and 47.834/110.876 ms
average/maximum observed frame interval, and their BMP bytes were identical at SHA-256
`59492c3ecff0e684b6bb32d0682449037af02916deccdce8ffedde91cc861c8c`. The two 1080p runs measured
48.103/113.588 ms and 47.711/91.990 ms average/maximum while the interactive window remained native
size; their BMP bytes were identical at SHA-256
`2ac6b32216e702e8ab8cd0d870ba137386a733979cd5a79f7b535614f3ac4511`.

Literal mode remained valid at 981,222 particles but measured 216.306 ms average and 772.773 ms
maximum, so adaptive is the highest-fidelity practical review mode for this 4K master. Both PNGs
were inspected at original resolution: the complete two-line wording, website typography,
capitalization, pale/cyan colors, glow, proportions, and centering are recognizable and unclipped;
adaptive coverage is nearly continuous at normal viewing size. These findings are execution
evidence only. Final visual acceptance and any merge remain owner gates.
