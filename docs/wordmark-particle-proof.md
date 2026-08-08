# Website-derived `blAIne` / `Home Platform` particle revision

## Status and authoritative provenance

This governed revision candidate uses the original wordmark treatment from the owner's local
`blaineai.me` website and now corrects the particle proof's rough settled contours. It is evidence
for owner visual review, not an accepted renderer or merged feature.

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
- Edge-quality revision authority: GACP handoff
  `074e223f9e690763f28c0b24f2a84501926d63f8`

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

The rough-edge cause was settled rendering, not target jitter: adaptive target centers are only
0.6 output pixels apart at 1280 by 800, while the clamped circular sprite diameter was 2.2 pixels.
Opaque overlapping circles therefore created scalloped curved and diagonal boundaries even at
exact target coordinates. The glow pass further softened the apparent `AI` contour.

The correction leaves scatter and most of the assembly unchanged. During only the final 0.85
seconds, beginning at 3.15 seconds, a smoothstep crossfade progressively reduces particle opacity
and radius while revealing a linearly filtered clean reconstruction uploaded from the unchanged
4K master. At 4.0 seconds, coordinates are explicitly assigned to exact target positions, particle
alpha is zero, and the clean source composite is fully opaque and stable for the hold. Restart
returns composite opacity to zero and particle opacity to one. This makes convergence continuous
without turning the animation into a logo-only crossfade.

A generated antialiased circle texture and `SDL_RenderGeometry` retain at most two particle
submissions: bounded cyan halos in one and particle geometry in the other. The clean reconstruction
is a third layer with one texture submission during convergence; at full settlement it is the only
draw submission. Thus particle glow remains separate and cannot deform the final glyph geometry.
Background clearing remains source-derived, source colors remain authoritative, cyan particle halo
alpha remains capped at 24, and no dependency changed.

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
  --mode adaptive --capture edge-settled-1080p.bmp --capture-size 1920x1080

./build/wordmark/apps/wordmark-demo/blaine-wordmark-demo \
  --mode adaptive --capture edge-near-1280p.bmp --capture-size 1280x800 --capture-time 3.7
```

`--capture` defaults to the assembled framebuffer after a one-second hold. `--capture-time`
selects an exact deterministic scene time from 0 through 3600 seconds for transition evidence.
`--capture-size` accepts positive sizes through 7680 by 4320 and uses the same off-screen path.

## Review evidence and observed Deck behavior

- Before: [prior adaptive hold at native 1280×800](evidence/wordmark-website-brand-adaptive-1280x800.png),
  SHA-256 `c43c7773aac485221441c87c4d1c7b91e0e353a219fccac88acc8017d97305ca`
- Transition: [corrected 3.7-second near-settled frame at 1280×800](evidence/wordmark-edge-corrected-near-1280x800.png),
  SHA-256 `b84d50999b6b04cc1e3b1a27edfc7094194b7ec281fbbe8fab9920566a2cc574`
- After: [corrected settled hold at native 1280×800](evidence/wordmark-edge-corrected-settled-1280x800.png),
  SHA-256 `7509de2cffb60086993f49be4f1db263dc65493a51997e5c3378b75f53c2b841`
- Production: [corrected settled hold at 1920×1080](evidence/wordmark-edge-corrected-settled-1920x1080.png),
  SHA-256 `570673464364790ab088979e0248f2f5eebcb9bb6740aa2ac57e2e85002633ee`

The corrected native adaptive transition runs rendered 247,142 particles on the actual
1280-by-800 Deck drawable with at most two particle submissions plus one clean-composite layer.
The two 3.7-second runs measured 49.482/111.638 ms and 49.658/119.595 ms average/maximum observed
frame intervals. The two five-second native runs measured 28.645/87.051 ms and 29.138/93.622 ms;
their fully settled frames use only the clean-composite submission. Two 1080p capture runs measured
29.235/113.028 ms and 29.532/108.769 ms while the interactive window remained native size.

Near-settled, native settled, and 1080p BMP pairs were byte-identical at SHA-256 values
`3455c6c291d763322a340efeaddce67637952250fb256bdfe6fbf95ed46badc5`,
`0d75c1a7c91f82bb4dbdb8b4f7d876023d9a4fdb1447a3a58136138f3bf091e3`, and
`6a61ac57874b4eb808699561a0c849fd040b2c10d0d06ca9118df18f7c6bf5e9` respectively.

All evidence was inspected at original resolution. Compared with the prior native hold, the
corrected `b` bowl, `e` curve and aperture, `A` diagonals, `n` shoulder, vertical stems, and subtitle
lose the chewed/scalloped circle boundary. The 3.7-second frame still exposes loose granular
particles without a last-frame pop. Both settled frames reproduce smooth anti-aliased source
contours, exact capitalization/layout, and a legible subtitle; cyan illumination remains bounded
outside a crisp `AI` silhouette. Literal remains available at 981,222 particles and adaptive at
247,142. These findings are execution evidence only; final visual acceptance and any merge remain
owner gates.
