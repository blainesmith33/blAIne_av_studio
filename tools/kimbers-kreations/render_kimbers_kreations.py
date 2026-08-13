#!/usr/bin/env python3
"""Deterministic Kimbers Kreations particle-wordmark renderer.

This is a Python implementation of the validated blAIne AV Studio preferred
wordmark timeline: image-derived particles enter from the four frame edges,
follow deterministic curved paths for four seconds, converge into an exact
source composite, hold for three seconds, and fade to black over the final
half second.
"""

from __future__ import annotations

import argparse
import hashlib
import json
import math
import subprocess
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw, ImageFilter, ImageFont


WIDTH = 1920
HEIGHT = 1080
SOURCE_WIDTH = 960
SOURCE_HEIGHT = 540
FPS = 60
FRAME_COUNT = 450
ASSEMBLY_SECONDS = 4.0
INTRO_SECONDS = 0.65
CLEAN_REVEAL_START = 3.15
CLEAN_REVEAL_SECONDS = ASSEMBLY_SECONDS - CLEAN_REVEAL_START
HOLD_LAST_FRAME = 419
FADE_LAST_FRAME = 449
ARTWORK_FILL = 0.90
SEED = 0x626C41496E65

ROYAL_BLUE = (65, 105, 225)
ROYAL_PURPLE = (120, 81, 169)
BACKGROUND = (0, 0, 0)
FONT_PATH = Path("/usr/share/fonts/opentype/urw-base35/URWBookman-Demi.otf")


def smoothstep(value: float) -> float:
    bounded = max(0.0, min(1.0, value))
    return bounded * bounded * (3.0 - 2.0 * bounded)


class StableRandom:
    """SplitMix64 generator matching the C++ wordmark renderer."""

    def __init__(self, seed: int) -> None:
        self.state = seed & 0xFFFFFFFFFFFFFFFF

    def next(self) -> int:
        self.state = (self.state + 0x9E3779B97F4A7C15) & 0xFFFFFFFFFFFFFFFF
        value = self.state
        value = ((value ^ (value >> 30)) * 0xBF58476D1CE4E5B9) & 0xFFFFFFFFFFFFFFFF
        value = ((value ^ (value >> 27)) * 0x94D049BB133111EB) & 0xFFFFFFFFFFFFFFFF
        return (value ^ (value >> 31)) & 0xFFFFFFFFFFFFFFFF

    def unit(self) -> float:
        return float(self.next() >> 11) * (1.0 / 9007199254740992.0)


def centered_text(draw: ImageDraw.ImageDraw, text: str, y: int, color: tuple[int, int, int], font: ImageFont.FreeTypeFont) -> None:
    box = draw.textbbox((0, 0), text, font=font, stroke_width=1)
    text_width = box[2] - box[0]
    x = (SOURCE_WIDTH - text_width) // 2 - box[0]
    draw.text((x, y), text, font=font, fill=color, stroke_width=1, stroke_fill=color)


def build_source(path: Path) -> Image.Image:
    if not FONT_PATH.exists():
        raise FileNotFoundError(f"required font not found: {FONT_PATH}")
    source = Image.new("RGB", (SOURCE_WIDTH, SOURCE_HEIGHT), BACKGROUND)
    draw = ImageDraw.Draw(source)
    font = ImageFont.truetype(str(FONT_PATH), 152)
    centered_text(draw, "Kimbers", 85, ROYAL_BLUE, font)
    centered_text(draw, "Kreations", 268, ROYAL_PURPLE, font)
    path.parent.mkdir(parents=True, exist_ok=True)
    source.save(path, optimize=True)
    return source


def derive_targets(source: Image.Image) -> tuple[np.ndarray, np.ndarray, np.ndarray]:
    pixels = np.asarray(source, dtype=np.uint8)
    targets: list[tuple[float, float]] = []
    colors: list[tuple[int, int, int]] = []
    glow: list[bool] = []
    for block_y in range(0, SOURCE_HEIGHT, 2):
        for block_x in range(0, SOURCE_WIDTH, 2):
            block = pixels[block_y : block_y + 2, block_x : block_x + 2]
            distance = block.max(axis=2)
            flat_index = int(distance.argmax())
            if int(distance.flat[flat_index]) <= 16:
                continue
            local_y, local_x = np.unravel_index(flat_index, distance.shape)
            x = block_x + int(local_x)
            y = block_y + int(local_y)
            color = tuple(int(v) for v in pixels[y, x])
            targets.append(((x + 0.5) / SOURCE_WIDTH, (y + 0.5) / SOURCE_HEIGHT))
            colors.append(color)
            glow.append(color[2] > color[0] + 20 and color[1] > color[0] + 10)

    target_array = np.asarray(targets, dtype=np.float32)
    color_array = np.asarray(colors, dtype=np.uint8)
    glow_array = np.asarray(glow, dtype=bool)

    random = StableRandom(SEED)
    order = np.arange(len(target_array), dtype=np.int32)
    for index in range(len(order), 1, -1):
        swap_index = random.next() % index
        order[index - 1], order[swap_index] = order[swap_index], order[index - 1]
    return target_array[order], color_array[order], glow_array[order]


def derive_motion(count: int) -> tuple[np.ndarray, np.ndarray]:
    random = StableRandom(SEED)
    # Consume the same Fisher-Yates values used while shuffling targets.
    for index in range(count, 1, -1):
        random.next()

    starts = np.empty((count, 2), dtype=np.float32)
    arcs = np.empty((count, 2), dtype=np.float32)
    margin = 0.025
    for index in range(count):
        edge = random.next() % 4
        across = random.unit()
        if edge == 0:
            starts[index] = (margin + across * (1.0 - 2.0 * margin), margin)
        elif edge == 1:
            starts[index] = (1.0 - margin, margin + across * (1.0 - 2.0 * margin))
        elif edge == 2:
            starts[index] = (margin + across * (1.0 - 2.0 * margin), 1.0 - margin)
        else:
            starts[index] = (margin, margin + across * (1.0 - 2.0 * margin))
        arcs[index] = ((random.unit() * 2.0 - 1.0) * 0.075,
                       (random.unit() * 2.0 - 1.0) * 0.075)
    return starts, arcs


def placement() -> tuple[float, float, float, float]:
    scale = min(WIDTH * ARTWORK_FILL / SOURCE_WIDTH,
                HEIGHT * ARTWORK_FILL / SOURCE_HEIGHT)
    placed_width = SOURCE_WIDTH * scale
    placed_height = SOURCE_HEIGHT * scale
    return ((WIDTH - placed_width) * 0.5,
            (HEIGHT - placed_height) * 0.5,
            placed_width,
            placed_height)


def add_splats(frame: np.ndarray, x: np.ndarray, y: np.ndarray,
               colors: np.ndarray, opacity: float) -> None:
    if opacity <= 0.0:
        return
    # A compact antialiased-looking 3x3 particle footprint. The validated C++
    # renderer uses a 1.1-5.5 px clamped adaptive radius; this source resolves
    # to a radius of about 1.5 px at 1080p.
    offsets = ((0, 0, 1.0), (-1, 0, 0.62), (1, 0, 0.62),
               (0, -1, 0.62), (0, 1, 0.62),
               (-1, -1, 0.28), (1, -1, 0.28),
               (-1, 1, 0.28), (1, 1, 0.28))
    flat = frame.reshape(-1, 3)
    for dx, dy, coverage in offsets:
        xx = np.clip(x + dx, 0, WIDTH - 1)
        yy = np.clip(y + dy, 0, HEIGHT - 1)
        idx = yy * WIDTH + xx
        values = np.rint(colors.astype(np.float32) * (opacity * coverage)).astype(np.uint8)
        for channel in range(3):
            np.maximum.at(flat[:, channel], idx, values[:, channel])


def add_blue_glow(frame: np.ndarray, x: np.ndarray, y: np.ndarray,
                  glow_mask: np.ndarray, opacity: float) -> None:
    if opacity <= 0.0 or not glow_mask.any():
        return
    glow_w, glow_h = WIDTH // 4, HEIGHT // 4
    glow = np.zeros((glow_h, glow_w), dtype=np.uint8)
    gx = np.clip(x[glow_mask] // 4, 0, glow_w - 1)
    gy = np.clip(y[glow_mask] // 4, 0, glow_h - 1)
    np.maximum.at(glow.reshape(-1), gy * glow_w + gx,
                  np.uint8(max(1, min(255, round(54 * opacity)))))
    glow_image = Image.fromarray(glow, mode="L").filter(ImageFilter.GaussianBlur(2.0))
    glow_image = glow_image.resize((WIDTH, HEIGHT), Image.Resampling.BILINEAR)
    alpha = np.asarray(glow_image, dtype=np.float32)[..., None] / 255.0
    tint = np.asarray(ROYAL_BLUE, dtype=np.float32)[None, None, :]
    lit = frame.astype(np.float32) + alpha * tint * 0.70
    np.copyto(frame, np.clip(lit, 0, 255).astype(np.uint8))


def render(output: Path, source_path: Path, evidence_dir: Path,
           frame_limit: int = FRAME_COUNT) -> dict[str, object]:
    source = build_source(source_path)
    targets, colors, glow_mask = derive_targets(source)
    starts, arcs = derive_motion(len(targets))
    left, top, placed_width, placed_height = placement()
    target_xy = np.column_stack((left + targets[:, 0] * placed_width,
                                 top + targets[:, 1] * placed_height)).astype(np.float32)
    start_xy = np.column_stack((starts[:, 0] * WIDTH,
                                starts[:, 1] * HEIGHT)).astype(np.float32)
    arc_xy = arcs * min(WIDTH, HEIGHT)

    placed_source = Image.new("RGB", (WIDTH, HEIGHT), BACKGROUND)
    resized = source.resize((round(placed_width), round(placed_height)), Image.Resampling.LANCZOS)
    placed_source.paste(resized, (round(left), round(top)))
    clean = np.asarray(placed_source, dtype=np.uint8)

    output.parent.mkdir(parents=True, exist_ok=True)
    evidence_dir.mkdir(parents=True, exist_ok=True)
    ffmpeg = [
        "ffmpeg", "-hide_banner", "-loglevel", "error", "-y",
        "-f", "rawvideo", "-pixel_format", "rgb24",
        "-video_size", f"{WIDTH}x{HEIGHT}", "-framerate", str(FPS),
        "-i", "-", "-an", "-frames:v", str(frame_limit),
        "-c:v", "libx264", "-preset", "slow", "-crf", "10",
        "-pix_fmt", "yuv420p", "-r", str(FPS), "-g", str(FPS),
        "-keyint_min", str(FPS), "-sc_threshold", "0", "-threads", "1",
        "-fflags", "+bitexact", "-flags:v", "+bitexact", "-map_metadata", "-1",
        "-metadata", "creation_time=1970-01-01T00:00:00Z", "-movflags", "+faststart",
        str(output),
    ]
    process = subprocess.Popen(ffmpeg, stdin=subprocess.PIPE)
    assert process.stdin is not None
    evidence_frames = {0, 60, 120, 180, 239, 330, 419, 435, 449}
    captured: dict[int, Image.Image] = {}
    try:
        for frame_index in range(frame_limit):
            elapsed = frame_index / FPS
            progress = smoothstep(elapsed / ASSEMBLY_SECONDS)
            arc_strength = math.sin(math.pi * progress)
            clean_opacity = smoothstep((elapsed - CLEAN_REVEAL_START) / CLEAN_REVEAL_SECONDS)
            intro = 0.15 + 0.85 * smoothstep(elapsed / INTRO_SECONDS)
            particle_opacity = intro * (1.0 - clean_opacity)

            if elapsed >= ASSEMBLY_SECONDS:
                positions = target_xy
            else:
                positions = start_xy + (target_xy - start_xy) * progress + arc_xy * arc_strength
            x = np.rint(positions[:, 0]).astype(np.int32)
            y = np.rint(positions[:, 1]).astype(np.int32)

            frame = np.zeros((HEIGHT, WIDTH, 3), dtype=np.uint8)
            add_blue_glow(frame, x, y, glow_mask, particle_opacity)
            add_splats(frame, x, y, colors, particle_opacity)
            if clean_opacity > 0.0:
                blended = (frame.astype(np.float32) * (1.0 - clean_opacity) +
                           clean.astype(np.float32) * clean_opacity)
                frame = np.rint(blended).astype(np.uint8)

            if frame_index > HOLD_LAST_FRAME:
                fade_progress = ((frame_index - HOLD_LAST_FRAME) /
                                 (FADE_LAST_FRAME - HOLD_LAST_FRAME))
                frame = np.rint(frame.astype(np.float32) * (1.0 - fade_progress)).astype(np.uint8)

            if frame_index in evidence_frames:
                captured[frame_index] = Image.fromarray(frame.copy(), mode="RGB")
            process.stdin.write(frame.tobytes())
    finally:
        process.stdin.close()
    return_code = process.wait()
    if return_code != 0:
        raise RuntimeError(f"ffmpeg exited with status {return_code}")

    if frame_limit == FRAME_COUNT:
        sheet = Image.new("RGB", (WIDTH // 2 * 3, HEIGHT // 2 * 3), BACKGROUND)
        for index, frame_number in enumerate(sorted(evidence_frames)):
            thumb = captured[frame_number].resize((WIDTH // 2, HEIGHT // 2), Image.Resampling.LANCZOS)
            sheet.paste(thumb, ((index % 3) * (WIDTH // 2), (index // 3) * (HEIGHT // 2)))
        sheet.save(evidence_dir / "contact-sheet.png", optimize=True)

    return {"particle_count": len(targets), "captured": sorted(captured)}


def validate(output: Path) -> dict[str, object]:
    probe = subprocess.run([
        "ffprobe", "-v", "error", "-show_entries",
        "stream=codec_type,codec_name,width,height,pix_fmt,r_frame_rate,nb_frames:format=duration",
        "-of", "json", str(output),
    ], check=True, capture_output=True, text=True)
    metadata = json.loads(probe.stdout)
    video = next(stream for stream in metadata["streams"] if stream["codec_type"] == "video")
    checks = {
        "codec": video["codec_name"] == "h264",
        "resolution": video["width"] == WIDTH and video["height"] == HEIGHT,
        "pixel_format": video["pix_fmt"] == "yuv420p",
        "frame_rate": video["r_frame_rate"] == "60/1",
        "frame_count": int(video["nb_frames"]) == FRAME_COUNT,
        "duration": abs(float(metadata["format"]["duration"]) - 7.5) < 1e-6,
    }
    subprocess.run(["ffmpeg", "-hide_banner", "-loglevel", "error", "-i", str(output),
                    "-f", "null", "-"], check=True)
    if not all(checks.values()):
        raise RuntimeError(f"validation failed: {checks}")
    return checks


def sha256(path: Path) -> str:
    digest = hashlib.sha256()
    with path.open("rb") as handle:
        for chunk in iter(lambda: handle.read(1024 * 1024), b""):
            digest.update(chunk)
    return digest.hexdigest()


def main() -> None:
    parser = argparse.ArgumentParser()
    parser.add_argument("--output-root", type=Path, default=Path("output"))
    parser.add_argument("--frame-limit", type=int, default=FRAME_COUNT)
    args = parser.parse_args()
    root = args.output_root.resolve()
    output = root / "Kimbers-Kreations-particle-wordmark.mp4"
    source = root / "Kimbers-Kreations-source.png"
    evidence = root / "evidence"
    render_result = render(output, source, evidence, args.frame_limit)
    print(json.dumps(render_result, indent=2))
    if args.frame_limit == FRAME_COUNT:
        checks = validate(output)
        manifest = {
            "schema": "kimbers-kreations-particle-wordmark-v1",
            "source_process": "blAIne AV Studio preferred deterministic wordmark timeline",
            "colors": {"royal_blue": "#4169E1", "royal_purple": "#7851A9"},
            "render": {
                "resolution": "1920x1080", "fps": FPS,
                "frame_count": FRAME_COUNT, "duration_seconds": 7.5,
                "formation_frames": [0, 239], "hold_frames": [240, 419],
                "fade_frames": [420, 449],
                "particle_count": render_result["particle_count"],
            },
            "encoding": {
                "codec": "h264/libx264", "pixel_format": "yuv420p",
                "preset": "slow", "crf": 10, "threads": 1, "audio": False,
            },
            "validation": {**checks, "full_decode": True},
            "artifact": {
                "filename": output.name, "sha256": sha256(output),
                "bytes": output.stat().st_size,
            },
        }
        (root / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n")
        print(json.dumps(manifest, indent=2))


if __name__ == "__main__":
    main()

# Artifact branch trigger.
