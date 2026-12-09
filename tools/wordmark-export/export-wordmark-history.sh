#!/usr/bin/env bash

set -euo pipefail

readonly SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
readonly REPO_ROOT="$(git -C "$SCRIPT_DIR" rev-parse --show-toplevel)"
readonly OUTPUT_ROOT="${BLAINE_WORDMARK_EXPORT_ROOT:-$REPO_ROOT/exports/wordmark-history/2026-08-08}"
readonly SDK="org.freedesktop.Sdk//25.08"
readonly FPS=60
readonly FRAME_COUNT=360

readonly BASELINE_COMMIT="6c6398ae69b0675cd322efda79a5f05619f29553"
readonly MASK_COMMIT="1c218588b17bdf41307b69f821f8a079d029e27f"
readonly HD_COMMIT="550b2e85f22eec935eafcd88411beff0c0cc616a"
readonly HOME_COMMIT="76071acbc96323079292111c12a26e88f2681938"
readonly WEBSITE_COMMIT="ca1c078f9bc77b91c2597ab261485256048cb377"
readonly EDGE_COMMIT="149efd9e9e8b2c58a287a5506d1f83e87262e0c2"

readonly MASK_SHA="1b52d35d5d205507e0213cb65585b60e70089c614bd3ff5048f8868eca7363b2"
readonly HD_SHA="f3bf3f482783e691ebda84f5311fa6636f810fd4a64b3831439f08fab3320330"
readonly HOME_SHA="36f72f7ff66d717987452083970deede81d1441411ebb09dee898e6f24266f66"
readonly WEBSITE_SHA="d7938109c90f7c8f5fb74b9b5f6637068f03c39e3889b1ad76c3293211f49048"

require_command()
{
    command -v "$1" >/dev/null 2>&1 || {
        echo "required command unavailable: $1" >&2
        exit 1
    }
}

verify_blob()
{
    local commit="$1"
    local path="$2"
    local expected="$3"
    local actual
    actual="$(git -C "$REPO_ROOT" show "$commit:$path" | sha256sum | cut -d ' ' -f 1)"
    if [[ "$actual" != "$expected" ]]; then
        echo "historical source mismatch: $commit:$path" >&2
        exit 1
    fi
}

preflight()
{
    local command
    for command in cut git sha256sum; do
        require_command "$command"
    done
    local commit
    for commit in "$BASELINE_COMMIT" "$MASK_COMMIT" "$HD_COMMIT" "$HOME_COMMIT" \
                  "$WEBSITE_COMMIT" "$EDGE_COMMIT"; do
        git -C "$REPO_ROOT" cat-file -e "$commit^{commit}"
    done
    if git -C "$REPO_ROOT" cat-file -e \
        "$BASELINE_COMMIT:apps/wordmark-demo" 2>/dev/null; then
        echo "baseline exclusion invalid: wordmark demo unexpectedly exists" >&2
        exit 1
    fi
    verify_blob "$MASK_COMMIT" \
        "apps/wordmark-demo/assets/blaine-wordmark.mask" "$MASK_SHA"
    verify_blob "$HD_COMMIT" \
        "apps/wordmark-demo/assets/blaine-wordmark-source.png" "$HD_SHA"
    verify_blob "$HOME_COMMIT" \
        "apps/wordmark-demo/assets/blaine-wordmark-source.png" "$HOME_SHA"
    verify_blob "$WEBSITE_COMMIT" \
        "apps/wordmark-demo/assets/blaine-wordmark-source.png" "$WEBSITE_SHA"
    verify_blob "$EDGE_COMMIT" \
        "apps/wordmark-demo/assets/blaine-wordmark-source.png" "$WEBSITE_SHA"
    if [[ "${1:-}" == "inventory" ]]; then
        return
    fi
    for command in ffmpeg ffprobe flatpak jq tar; do
        require_command "$command"
    done
    flatpak info "$SDK" >/dev/null
    flatpak run --command=sh "$SDK" -c '
        set -eu
        command -v cmake >/dev/null
        command -v c++ >/dev/null
        command -v ninja >/dev/null
        command -v pkg-config >/dev/null
        pkg-config --exists sdl2 libpng
    '
    ffmpeg -hide_banner -encoders 2>/dev/null | grep 'libx264' >/dev/null
}

if [[ "${1:-}" == "--check" ]]; then
    preflight inventory
    echo "wordmark export inventory check passed"
    exit 0
fi
if [[ $# -ne 0 ]]; then
    echo "usage: $0 [--check]" >&2
    exit 2
fi

preflight

mkdir -p "$OUTPUT_ROOT/evidence"
readonly TEMP_ROOT="$(mktemp -d /tmp/blaine-wordmark-export.XXXXXX)"
trap 'rm -rf -- "$TEMP_ROOT"' EXIT
mkdir -p "$TEMP_ROOT/entries"

archive_revision()
{
    local commit="$1"
    local snapshot="$2"
    mkdir -p "$snapshot"
    git -C "$REPO_ROOT" archive "$commit" | tar -x -C "$snapshot"
}

build_exporter()
{
    local snapshot="$1"
    local build_dir="$2"
    local exporter_source="$3"
    local exporter_binary="$4"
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
                -I"$5" \
                "$3" \
                "$2/apps/wordmark-demo/libblaine_wordmark_demo_model.a" \
                "$2/engine/libblaine_av.a" \
                $(pkg-config --cflags --libs sdl2 libpng) \
                -o "$4"
        ' sh "$snapshot" "$build_dir" "$exporter_source" "$exporter_binary" "$SCRIPT_DIR"
}

encode_raw()
{
    local raw="$1"
    local input_size="$2"
    local output="$3"
    local -a filter=()
    if [[ "$input_size" == "960x540" ]]; then
        filter=(-vf "scale=1920:1080:flags=neighbor")
    fi
    ffmpeg -hide_banner -loglevel error -y \
        -f rawvideo -pixel_format rgba -video_size "$input_size" -framerate "$FPS" \
        -i "$raw" "${filter[@]}" -an -frames:v "$FRAME_COUNT" \
        -c:v libx264 -preset slow -crf 10 -pix_fmt yuv420p \
        -r "$FPS" -g "$FPS" -keyint_min "$FPS" -sc_threshold 0 -threads 1 \
        -fflags +bitexact -flags:v +bitexact -map_metadata -1 \
        -metadata creation_time=1970-01-01T00:00:00Z -movflags +faststart "$output"
}

validate_mp4()
{
    local path="$1"
    local probe
    probe="$(ffprobe -v error -show_entries \
        stream=codec_type,codec_name,width,height,pix_fmt,r_frame_rate,nb_frames:format=duration \
        -of json "$path")"
    jq -e '
        ([.streams[] | select(.codec_type == "video")] | length) == 1 and
        ([.streams[] | select(.codec_type == "audio")] | length) == 0 and
        (.streams[] | select(.codec_type == "video") |
            .codec_name == "h264" and .width == 1920 and .height == 1080 and
            .pix_fmt == "yuv420p" and .r_frame_rate == "60/1" and .nb_frames == "360") and
        ((.format.duration | tonumber) == 6)
    ' <<<"$probe" >/dev/null
    ffmpeg -hide_banner -loglevel error -i "$path" -f null -
}

export_revision()
{
    local number="$1"
    local slug="$2"
    local label="$3"
    local commit="$4"
    local kind="$5"
    local source_relative="$6"
    local source_sha="$7"
    local mode="$8"
    local input_size="$9"
    local background="${10}"
    local particle_count="${11}"
    local filename="${number}-${slug}.mp4"
    local snapshot="$TEMP_ROOT/${number}-source"
    local build_dir="$TEMP_ROOT/${number}-build"
    local exporter_binary="$TEMP_ROOT/${number}-exporter"
    local exporter_source="$SCRIPT_DIR/export_${kind}_raw.cpp"
    local raw_a="$TEMP_ROOT/${number}-a.rgba"
    local raw_b="$TEMP_ROOT/${number}-b.rgba"
    local mp4_a="$OUTPUT_ROOT/$filename"
    local mp4_b="$TEMP_ROOT/${number}-repeat.mp4"
    local source_path

    echo "[$number/05] archiving and building $label"
    archive_revision "$commit" "$snapshot"
    source_path="$snapshot/$source_relative"
    build_exporter "$snapshot" "$build_dir" "$exporter_source" "$exporter_binary"

    local -a exporter_arguments=("$source_path" "$raw_a" "$FRAME_COUNT" "$FPS")
    if [[ "$kind" != "mask" ]]; then
        exporter_arguments+=("$mode")
    fi
    if [[ "$kind" == "image" ]]; then
        if [[ "$background" == "source" ]]; then
            exporter_arguments+=("source")
        else
            exporter_arguments+=("fixed")
        fi
    fi

    echo "[$number/05] rendering deterministic pass A"
    flatpak run --filesystem="$TEMP_ROOT" --command=env "$SDK" \
        SDL_VIDEODRIVER=dummy "$exporter_binary" "${exporter_arguments[@]}"
    local raw_sha_a
    raw_sha_a="$(sha256sum "$raw_a" | cut -d ' ' -f 1)"
    encode_raw "$raw_a" "$input_size" "$mp4_a"
    rm -f -- "$raw_a"

    exporter_arguments[1]="$raw_b"
    echo "[$number/05] rendering deterministic pass B"
    flatpak run --filesystem="$TEMP_ROOT" --command=env "$SDK" \
        SDL_VIDEODRIVER=dummy "$exporter_binary" "${exporter_arguments[@]}"
    local raw_sha_b
    raw_sha_b="$(sha256sum "$raw_b" | cut -d ' ' -f 1)"
    [[ "$raw_sha_a" == "$raw_sha_b" ]]
    encode_raw "$raw_b" "$input_size" "$mp4_b"
    rm -f -- "$raw_b"
    cmp -s "$mp4_a" "$mp4_b"
    rm -f -- "$mp4_b"

    validate_mp4 "$mp4_a"
    local frame="$OUTPUT_ROOT/evidence/${number}-${slug}-frame-0300.png"
    ffmpeg -hide_banner -loglevel error -y -ss 5 -i "$mp4_a" -frames:v 1 "$frame"
    local mp4_sha mp4_bytes frame_sha
    mp4_sha="$(sha256sum "$mp4_a" | cut -d ' ' -f 1)"
    mp4_bytes="$(stat -c %s "$mp4_a")"
    frame_sha="$(sha256sum "$frame" | cut -d ' ' -f 1)"

    jq -n \
        --arg filename "$filename" \
        --arg label "$label" \
        --arg commit "$commit" \
        --arg source_path "$source_relative" \
        --arg source_sha256 "$source_sha" \
        --arg mode "$mode" \
        --arg internal_resolution "$input_size" \
        --arg background "$background" \
        --argjson particle_count "$particle_count" \
        --arg raw_sha256 "$raw_sha_a" \
        --arg mp4_sha256 "$mp4_sha" \
        --argjson mp4_bytes "$mp4_bytes" \
        --arg frame_path "evidence/${number}-${slug}-frame-0300.png" \
        --arg frame_sha256 "$frame_sha" '
        {
            filename: $filename,
            label: $label,
            source_commit: $commit,
            source_asset: {path: $source_path, sha256: $source_sha256},
            render: {
                mode: $mode,
                particle_count: $particle_count,
                background: $background,
                internal_resolution: $internal_resolution,
                output_resolution: "1920x1080",
                fps: 60,
                frame_count: 360,
                duration_seconds: 6,
                clock: "offline fixed-step frame_index/60"
            },
            encoding: {
                container: "mp4",
                codec: "h264/libx264",
                pixel_format: "yuv420p",
                preset: "slow",
                crf: 10,
                threads: 1,
                audio: false
            },
            validation: {
                raw_repeat_sha256: $raw_sha256,
                byte_identical_repeat_encode: true,
                ffprobe: "PASS",
                full_decode: "PASS"
            },
            artifact: {sha256: $mp4_sha256, bytes: $mp4_bytes},
            representative_frame: {path: $frame_path, sha256: $frame_sha256}
        }
    ' >"$TEMP_ROOT/entries/${number}.json"
}

export_revision "01" "provisional-mask-proof" \
    "Provisional plaintext-mask proof" "$MASK_COMMIT" "mask" \
    "apps/wordmark-demo/assets/blaine-wordmark.mask" "$MASK_SHA" \
    "historical-default" "960x540" "fixed-050911" "774"
export_revision "02" "hd-image-derived-wordmark" \
    "HD image-derived wordmark" "$HD_COMMIT" "image" \
    "apps/wordmark-demo/assets/blaine-wordmark-source.png" "$HD_SHA" \
    "literal" "1920x1080" "fixed-101419" "12369"
export_revision "03" "hd-home-platform-generated-artwork" \
    "HD blAIne / Home Platform generated artwork" "$HOME_COMMIT" "image" \
    "apps/wordmark-demo/assets/blaine-wordmark-source.png" "$HOME_SHA" \
    "literal" "1920x1080" "source" "120397"
export_revision "04" "website-brand-wordmark" \
    "Website-derived brand wordmark" "$WEBSITE_COMMIT" "image" \
    "apps/wordmark-demo/assets/blaine-wordmark-source.png" "$WEBSITE_SHA" \
    "adaptive" "1920x1080" "source" "247142"
export_revision "05" "edge-cleaned-preferred-wordmark" \
    "Edge-cleaned preferred wordmark" "$EDGE_COMMIT" "edge" \
    "apps/wordmark-demo/assets/blaine-wordmark-source.png" "$WEBSITE_SHA" \
    "adaptive" "1920x1080" "source" "247142"

ffmpeg -hide_banner -loglevel error -y \
    -i "$OUTPUT_ROOT/evidence/01-provisional-mask-proof-frame-0300.png" \
    -i "$OUTPUT_ROOT/evidence/02-hd-image-derived-wordmark-frame-0300.png" \
    -i "$OUTPUT_ROOT/evidence/03-hd-home-platform-generated-artwork-frame-0300.png" \
    -i "$OUTPUT_ROOT/evidence/04-website-brand-wordmark-frame-0300.png" \
    -i "$OUTPUT_ROOT/evidence/05-edge-cleaned-preferred-wordmark-frame-0300.png" \
    -filter_complex \
        '[0:v]scale=384:216[a];[1:v]scale=384:216[b];[2:v]scale=384:216[c];[3:v]scale=384:216[d];[4:v]scale=384:216[e];[a][b][c][d][e]hstack=inputs=5' \
    -frames:v 1 "$OUTPUT_ROOT/evidence/contact-sheet.png"

jq -s \
    --arg baseline "$BASELINE_COMMIT" \
    --arg contact_sheet_sha256 \
        "$(sha256sum "$OUTPUT_ROOT/evidence/contact-sheet.png" | cut -d ' ' -f 1)" '
    {
        schema: "blAIne-wordmark-history-export-manifest-v1",
        collection: "all distinct runnable governed wordmark revisions through edge quality",
        deterministic: true,
        preferred_export: "05-edge-cleaned-preferred-wordmark.mp4",
        excluded_revisions: [{
            commit: $baseline,
            reason: "governed continuity baseline predates the wordmark demo"
        }],
        contact_sheet: {
            path: "evidence/contact-sheet.png",
            sha256: $contact_sheet_sha256
        },
        exports: .
    }
' "$TEMP_ROOT"/entries/*.json >"$OUTPUT_ROOT/manifest.json"

{
    echo '# blAIne governed wordmark MP4 history'
    echo
    echo 'Five distinct runnable governed revisions are exported in chronological order.'
    echo 'All files are deterministic offline 1920x1080, 60 fps, H.264/yuv420p MP4s with no audio.'
    echo
    echo '| File | Source commit | Mode | SHA-256 |'
    echo '|---|---|---|---|'
    jq -r '.exports[] | "| `\(.filename)` | `\(.source_commit)` | \(.render.mode) | `\(.artifact.sha256)` |"' \
        "$OUTPUT_ROOT/manifest.json"
    echo
    echo 'Preferred current artifact: `05-edge-cleaned-preferred-wordmark.mp4`.'
    echo 'See `manifest.json` for source-art hashes, fixed-clock details, repeatability, and probes.'
} >"$OUTPUT_ROOT/README.md"

echo "wordmark history export complete: $OUTPUT_ROOT"
