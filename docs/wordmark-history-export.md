# Governed wordmark history export

The export pipeline preserves every distinct runnable governed wordmark revision through the
edge-quality implementation as a deterministic 1920×1080, 60 fps, H.264/yuv420p MP4 with no
audio. It reads each historical implementation from its exact Git commit without switching or
modifying the caller's worktree.

Run the inventory-only guard with:

```sh
tools/wordmark-export/export-wordmark-history.sh --check
```

Run the complete export with:

```sh
tools/wordmark-export/export-wordmark-history.sh
```

The untracked output root is `exports/wordmark-history/2026-08-08/`. It contains five numbered
MP4s, `manifest.json`, a concise `README.md`, representative frames, and a contact sheet. Set
`BLAINE_WORDMARK_EXPORT_ROOT` to place the untracked output elsewhere.

Compact durable evidence is retained in the repository as the
[export manifest](wordmark-history-export-manifest.json) and
[settled-frame contact sheet](evidence/wordmark-history-mp4-contact-sheet.png).

## Preserved sequence

| # | Revision | Source commit | Authentic mode |
|---:|---|---|---|
| 01 | Provisional plaintext-mask proof | `1c218588b17bdf41307b69f821f8a079d029e27f` | historical default |
| 02 | HD image-derived wordmark | `550b2e85f22eec935eafcd88411beff0c0cc616a` | literal |
| 03 | HD `blAIne` / `Home Platform` generated artwork | `76071acbc96323079292111c12a26e88f2681938` | literal |
| 04 | Website-derived brand wordmark | `ca1c078f9bc77b91c2597ab261485256048cb377` | adaptive |
| 05 | Edge-cleaned preferred wordmark | `149efd9e9e8b2c58a287a5506d1f83e87262e0c2` | adaptive |

The initial governed baseline (`6c6398ae69b0675cd322efda79a5f05619f29553`) is intentionally
excluded because it predates the wordmark demo. The first proof retains its original 960×540
pixel rendering and is scaled exactly 2×. Later revisions render directly at 1920×1080.

## Determinism and validation

For each revision, the pipeline archives the exact commit into a temporary snapshot, builds that
revision's model, and advances it on the fixed clock `frame_index / 60`. Two independent raw-frame
renders and two single-threaded libx264 encodes must be byte-identical. Each result must also pass
codec, pixel-format, resolution, frame-rate, frame-count, duration, no-audio, and full-decode
checks. The manifest records source-art, raw-frame, MP4, representative-frame, and contact-sheet
SHA-256 values.

Generated builds, raw frames, MP4s, and local export metadata are deliberately excluded from Git.

The five historical files remain immutable. The additive
[luminance-corrected preferred export](wordmark-preferred-export.md) supersedes file 05 only as the
future splash-screen master candidate; it does not rename, overwrite, delete, or regenerate the
historical collection.
