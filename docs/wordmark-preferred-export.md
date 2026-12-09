# Luminance-corrected preferred wordmark export

The preferred `blAIne` / `Home Platform` wordmark animation has an additive deterministic export at:

`exports/wordmark-preferred/2026-08-13/06-edge-cleaned-luminance-corrected-preferred-wordmark.mp4`

The MP4 remains ignored and local. The tracked
[manifest](wordmark-preferred-export-manifest.json) records its exact identity, export contract,
repeatability, and luminance audit. The compact
[contact sheet](evidence/wordmark-luminance-continuity-contact-sheet.png) covers the former
discontinuity windows, final convergence, settled hold, fade start, and final black frame.

## Correction

The earlier preferred render animated one shared particle radius for every image-derived target.
Although that radius changed continuously in floating-point scene state, SDL rasterized all 247,142
same-sized sprites across pixel-coverage thresholds on the same frames. The synchronized
quantization brightened the whole particle layer near frames 116 and 167. During clean-composite
convergence, the shared contour contraction crossed the threshold in reverse near frame 204 and
caused the matching brightness drop.

The corrected scene keeps particle radius constant while preserving the deterministic curved
four-second assembly. Particle intro opacity remains continuously eased over 0.65 seconds. From
3.15 through 4.0 seconds, particle and clean-composite opacities remain complementary and progress
continuously for 51 frames. The unchanged authoritative source reconstruction is the only settled
draw submission. The exporter then holds that exact source draw state for frames 240–419 and applies
a continuous linear fade over frames 420–449, ending in explicit black.

## Reproduce and validate

Run the fast contract check with:

```sh
tools/wordmark-export/export-wordmark-preferred.sh --check
```

Run the complete two-pass export with:

```sh
tools/wordmark-export/export-wordmark-preferred.sh
```

The pipeline requires the installed `org.freedesktop.Sdk//25.08` environment plus FFmpeg, ffprobe,
libx264, and jq. It renders twice from fresh scene state, requires byte-identical raw streams and
single-threaded encodes, verifies the exact stream and timing contract, proves the 180-frame source
hold and final black frame, performs a full decode, writes a per-frame luminance CSV/report, and
creates original-resolution evidence plus the compact contact sheet.

The luminance gate limits adjacent whole-frame YAVG changes outside the deliberate fade to 1.0 luma
unit. During the fade, luminance must be monotonically non-increasing and each step must remain at or
below 1.5 units. Final visual acceptance remains an owner gate.
