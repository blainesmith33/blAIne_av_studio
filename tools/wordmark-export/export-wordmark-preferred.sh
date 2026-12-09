#!/usr/bin/env bash

set -euo pipefail

readonly SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
readonly REPO_ROOT="$(git -C "$SCRIPT_DIR" rev-parse --show-toplevel)"
readonly OUTPUT_ROOT="${BLAINE_WORDMARK_PREFERRED_EXPORT_ROOT:-$REPO_ROOT/exports/wordmark-preferred/2026-08-13}"
readonly SDK="org.freedesktop.Sdk//25.08"
readonly SOURCE_RELATIVE="apps/wordmark-demo/assets/blaine-wordmark-source.png"
readonly SOURCE_SHA="d7938109c90f7c8f5fb74b9b5f6637068f03c39e3889b1ad76c3293211f49048"
readonly FILENAME="06-edge-cleaned-luminance-corrected-preferred-wordmark.mp4"
readonly FPS=60
readonly FRAME_COUNT=450
readonly WIDTH=1920
readonly HEIGHT=1080
readonly FRAME_BYTES=8294400
readonly FRAME_RGB_BYTES=6220800

require_command()
{
    command -v "$1" >/dev/null 2>&1 || {
        echo "required command unavailable: $1" >&2
        exit 1
    }
}

preflight()
{
    local command
    for command in awk git sha256sum; do
        require_command "$command"
    done
    local actual_source_sha
    actual_source_sha="$(sha256sum "$REPO_ROOT/$SOURCE_RELATIVE" | cut -d ' ' -f 1)"
    [[ "$actual_source_sha" == "$SOURCE_SHA" ]] || {
        echo "authoritative source artwork hash mismatch" >&2
        exit 1
    }
    bash -n "$SCRIPT_DIR/audit-wordmark-luminance.sh"
    if [[ "${1:-}" == "inventory" ]]; then
        return
    fi
    for command in cmp ffmpeg ffprobe flatpak jq stat; do
        require_command "$command"
    done
    flatpak info "$SDK" >/dev/null
    ffmpeg -hide_banner -encoders 2>/dev/null | grep 'libx264' >/dev/null
}

if [[ "${1:-}" == "--check" ]]; then
    preflight inventory
    echo "preferred wordmark export preflight passed"
    exit 0
fi
if [[ $# -ne 0 ]]; then
    echo "usage: $0 [--check]" >&2
    exit 2
fi

preflight
mkdir -p "$OUTPUT_ROOT/evidence"
readonly TEMP_ROOT="$(mktemp -d /tmp/blaine-wordmark-preferred.XXXXXX)"
trap 'rm -rf -- "$TEMP_ROOT"' EXIT
readonly BUILD_DIR="$TEMP_ROOT/build"
readonly EXPORTER="$TEMP_ROOT/export-edge-raw"
readonly RAW_A="$TEMP_ROOT/preferred-a.rgba"
readonly RAW_B="$TEMP_ROOT/preferred-b.rgba"
readonly MP4_A="$OUTPUT_ROOT/$FILENAME"
readonly MP4_B="$TEMP_ROOT/preferred-repeat.mp4"

flatpak run \
    --filesystem="$REPO_ROOT:ro" \
    --filesystem="$TEMP_ROOT" \
    --command=sh \
    "$SDK" \
    -c '
        set -eu
        cmake -S "$1" -B "$2" -G Ninja \
            -DBUILD_TESTING=OFF \
            -DBLAINE_BUILD_WORDMARK_DEMO=OFF \
            -DCMAKE_BUILD_TYPE=Release
        cmake --build "$2" --target blaine_wordmark_demo_model --parallel
        c++ -std=c++20 -O3 -Wall -Wextra -Wpedantic \
            -I"$1/apps/wordmark-demo/include" \
            -I"$1/engine/include" \
            -I"$4" \
            "$4/export_edge_raw.cpp" \
            "$2/apps/wordmark-demo/libblaine_wordmark_demo_model.a" \
            "$2/engine/libblaine_av.a" \
            $(pkg-config --cflags --libs sdl2 libpng) \
            -o "$3"
    ' sh "$REPO_ROOT" "$BUILD_DIR" "$EXPORTER" "$SCRIPT_DIR"

render_raw()
{
    local output="$1"
    flatpak run --filesystem="$REPO_ROOT:ro" --filesystem="$TEMP_ROOT" \
        --command=env "$SDK" SDL_VIDEODRIVER=dummy \
        "$EXPORTER" "$REPO_ROOT/$SOURCE_RELATIVE" "$output" \
        "$FRAME_COUNT" "$FPS" adaptive preferred
    [[ "$(stat -c %s "$output")" == "$((FRAME_BYTES * FRAME_COUNT))" ]]
}

encode_raw()
{
    local raw="$1"
    local output="$2"
    ffmpeg -hide_banner -loglevel error -y \
        -f rawvideo -pixel_format rgba -video_size "${WIDTH}x${HEIGHT}" \
        -framerate "$FPS" -i "$raw" -an -frames:v "$FRAME_COUNT" \
        -c:v libx264 -preset slow -crf 10 -pix_fmt yuv420p \
        -r "$FPS" -g "$FPS" -keyint_min "$FPS" -sc_threshold 0 -threads 1 \
        -fflags +bitexact -flags:v +bitexact -map_metadata -1 \
        -metadata creation_time=1970-01-01T00:00:00Z -movflags +faststart "$output"
}

echo "rendering deterministic preferred pass A"
render_raw "$RAW_A"
readonly RAW_SHA_A="$(sha256sum "$RAW_A" | cut -d ' ' -f 1)"
encode_raw "$RAW_A" "$MP4_A"

echo "rendering deterministic preferred pass B"
render_raw "$RAW_B"
readonly RAW_SHA_B="$(sha256sum "$RAW_B" | cut -d ' ' -f 1)"
echo "raw repeat sha256: $RAW_SHA_A"
[[ "$RAW_SHA_A" == "$RAW_SHA_B" ]]
encode_raw "$RAW_B" "$MP4_B"
echo "mp4 pass A sha256: $(sha256sum "$MP4_A" | cut -d ' ' -f 1)"
echo "mp4 pass B sha256: $(sha256sum "$MP4_B" | cut -d ' ' -f 1)"
cmp -s "$MP4_A" "$MP4_B"
echo "mp4 repeat comparison passed"

ffmpeg -hide_banner -loglevel error \
    -f rawvideo -pixel_format rgba -video_size "${WIDTH}x${HEIGHT}" \
    -framerate "$FPS" -i "$RAW_A" \
    -vf "select='between(n,240,419)'" -f framemd5 "$TEMP_ROOT/hold.framemd5"
[[ "$(awk -F, '!/^#/ {gsub(/[[:space:]]/, "", $6); print $6}' \
    "$TEMP_ROOT/hold.framemd5" | sort -u | wc -l)" == "1" ]]
echo "source hold-frame identity passed"

truncate -s "$FRAME_RGB_BYTES" "$TEMP_ROOT/black.rgb"
ffmpeg -hide_banner -loglevel error \
    -f rawvideo -pixel_format rgba -video_size "${WIDTH}x${HEIGHT}" \
    -framerate "$FPS" -i "$RAW_A" -vf "select='eq(n,449)',format=rgb24" \
    -frames:v 1 -f rawvideo "$TEMP_ROOT/final.rgb"
cmp -s "$TEMP_ROOT/black.rgb" "$TEMP_ROOT/final.rgb"
echo "final raw RGB frame is black"

readonly PROBE_JSON="$(ffprobe -v error -show_entries \
    stream=codec_type,codec_name,width,height,pix_fmt,r_frame_rate,nb_frames:format=duration \
    -of json "$MP4_A")"
jq -e '
    ([.streams[] | select(.codec_type == "video")] | length) == 1 and
    ([.streams[] | select(.codec_type == "audio")] | length) == 0 and
    (.streams[] | select(.codec_type == "video") |
        .codec_name == "h264" and .width == 1920 and .height == 1080 and
        .pix_fmt == "yuv420p" and .r_frame_rate == "60/1" and .nb_frames == "450") and
    ((.format.duration | tonumber) == 7.5)
' <<<"$PROBE_JSON" >/dev/null
echo "ffprobe contract passed"
ffmpeg -hide_banner -loglevel error -i "$MP4_A" -f null -
echo "full decode passed"

"$SCRIPT_DIR/audit-wordmark-luminance.sh" "$MP4_A" "$OUTPUT_ROOT"

readonly EVIDENCE_FRAMES=(110 115 120 160 166 172 198 204 210 240 330 419 420 435 449)
for frame in "${EVIDENCE_FRAMES[@]}"; do
    ffmpeg -hide_banner -loglevel error -y -i "$MP4_A" \
        -vf "select='eq(n,$frame)'" -vsync 0 -frames:v 1 \
        "$OUTPUT_ROOT/evidence/frame-$frame.png"
done

ffmpeg -hide_banner -loglevel error -y \
    -i "$OUTPUT_ROOT/evidence/frame-110.png" \
    -i "$OUTPUT_ROOT/evidence/frame-115.png" \
    -i "$OUTPUT_ROOT/evidence/frame-120.png" \
    -i "$OUTPUT_ROOT/evidence/frame-160.png" \
    -i "$OUTPUT_ROOT/evidence/frame-166.png" \
    -i "$OUTPUT_ROOT/evidence/frame-172.png" \
    -i "$OUTPUT_ROOT/evidence/frame-198.png" \
    -i "$OUTPUT_ROOT/evidence/frame-204.png" \
    -i "$OUTPUT_ROOT/evidence/frame-210.png" \
    -i "$OUTPUT_ROOT/evidence/frame-240.png" \
    -i "$OUTPUT_ROOT/evidence/frame-330.png" \
    -i "$OUTPUT_ROOT/evidence/frame-419.png" \
    -i "$OUTPUT_ROOT/evidence/frame-420.png" \
    -i "$OUTPUT_ROOT/evidence/frame-435.png" \
    -i "$OUTPUT_ROOT/evidence/frame-449.png" \
    -filter_complex \
        '[0:v]scale=384:216[a0];[1:v]scale=384:216[a1];[2:v]scale=384:216[a2];[3:v]scale=384:216[a3];[4:v]scale=384:216[a4];[5:v]scale=384:216[a5];[6:v]scale=384:216[a6];[7:v]scale=384:216[a7];[8:v]scale=384:216[a8];[9:v]scale=384:216[a9];[10:v]scale=384:216[a10];[11:v]scale=384:216[a11];[12:v]scale=384:216[a12];[13:v]scale=384:216[a13];[14:v]scale=384:216[a14];[a0][a1][a2][a3][a4]hstack=5[row0];[a5][a6][a7][a8][a9]hstack=5[row1];[a10][a11][a12][a13][a14]hstack=5[row2];[row0][row1][row2]vstack=3' \
    -frames:v 1 "$OUTPUT_ROOT/evidence/contact-sheet.png"

readonly MP4_SHA="$(sha256sum "$MP4_A" | cut -d ' ' -f 1)"
readonly MP4_BYTES="$(stat -c %s "$MP4_A")"
readonly CONTACT_SHA="$(sha256sum "$OUTPUT_ROOT/evidence/contact-sheet.png" | cut -d ' ' -f 1)"
jq -n \
    --arg filename "$FILENAME" \
    --arg source_path "$SOURCE_RELATIVE" \
    --arg source_sha256 "$SOURCE_SHA" \
    --arg raw_sha256 "$RAW_SHA_A" \
    --arg mp4_sha256 "$MP4_SHA" \
    --argjson mp4_bytes "$MP4_BYTES" \
    --arg contact_sha256 "$CONTACT_SHA" \
    --slurpfile luminance "$OUTPUT_ROOT/luminance-report.json" '
    {
        schema: "blAIne-wordmark-preferred-export-manifest-v1",
        preferred_export: $filename,
        source_asset: {path: $source_path, sha256: $source_sha256},
        render: {
            mode: "adaptive", resolution: "1920x1080", fps: 60,
            frame_count: 450, duration_seconds: 7.5,
            formation_and_convergence_frames: [0, 239],
            stable_hold_frames: [240, 419], fade_frames: [420, 449]
        },
        encoding: {
            container: "mp4", codec: "h264/libx264", pixel_format: "yuv420p",
            preset: "slow", crf: 10, threads: 1, audio: false
        },
        validation: {
            raw_repeat_sha256: $raw_sha256,
            byte_identical_repeat_encode: true,
            identical_source_hold_frames: true,
            final_raw_frame_black: true,
            ffprobe: "PASS", full_decode: "PASS", luminance: $luminance[0]
        },
        artifact: {sha256: $mp4_sha256, bytes: $mp4_bytes},
        evidence: {contact_sheet: "evidence/contact-sheet.png", sha256: $contact_sha256}
    }
' >"$OUTPUT_ROOT/manifest.json"

{
    echo '# blAIne luminance-corrected preferred wordmark export'
    echo
    echo "Artifact: \`$FILENAME\`"
    echo "SHA-256: \`$MP4_SHA\`"
    echo 'The local manifest, luminance CSV/report, original-resolution evidence frames, and compact contact sheet record validation.'
} >"$OUTPUT_ROOT/README.md"

rm -f -- "$RAW_A" "$RAW_B" "$MP4_B"
echo "preferred wordmark export complete: $MP4_A"
