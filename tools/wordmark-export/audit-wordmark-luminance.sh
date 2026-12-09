#!/usr/bin/env bash

set -euo pipefail

if [[ $# -ne 2 ]]; then
    echo "usage: $0 MP4 OUTPUT_DIRECTORY" >&2
    exit 2
fi

readonly INPUT_MP4="$1"
readonly OUTPUT_DIRECTORY="$2"
readonly CSV_PATH="$OUTPUT_DIRECTORY/luminance.csv"
readonly REPORT_PATH="$OUTPUT_DIRECTORY/luminance-report.json"
readonly METADATA_PATH="$OUTPUT_DIRECTORY/.signalstats.txt"

command -v ffmpeg >/dev/null 2>&1
mkdir -p "$OUTPUT_DIRECTORY"

ffmpeg -hide_banner -loglevel error -i "$INPUT_MP4" \
    -vf "signalstats,metadata=print:file=$METADATA_PATH" -f null -

awk '
    BEGIN { print "frame,yavg,delta" }
    /^frame:/ {
        split($1, parts, ":")
        frame = parts[2]
    }
    /^lavfi.signalstats.YAVG=/ {
        split($0, parts, "=")
        yavg = parts[2] + 0.0
        if (!seen) {
            printf "%d,%.6f,\n", frame, yavg
            seen = 1
        } else {
            printf "%d,%.6f,%.6f\n", frame, yavg, yavg - previous
        }
        previous = yavg
    }
' "$METADATA_PATH" >"$CSV_PATH"

awk -F, '
    function absolute(value) { return value < 0 ? -value : value }
    NR == 2 {
        frame_count = 1
        first_yavg = $2 + 0.0
        last_yavg = first_yavg
        next
    }
    NR > 2 {
        frame = $1 + 0
        yavg = $2 + 0.0
        delta = $3 + 0.0
        magnitude = absolute(delta)
        ++frame_count
        last_yavg = yavg

        if (!have_positive || delta > maximum_positive) {
            maximum_positive = delta
            maximum_positive_frame = frame
            have_positive = 1
        }
        if (!have_negative || delta < maximum_negative) {
            maximum_negative = delta
            maximum_negative_frame = frame
            have_negative = 1
        }

        if (frame <= 419) {
            if (magnitude > nonfade_maximum) {
                nonfade_maximum = magnitude
                nonfade_maximum_frame = frame
            }
            if (magnitude > 1.0 + 0.000001) {
                failure = 1
            }
        } else {
            if (magnitude > fade_maximum) {
                fade_maximum = magnitude
                fade_maximum_frame = frame
            }
            if (delta > 0.000001) {
                fade_monotonic_failure = 1
                failure = 1
            }
            if (magnitude > 1.5 + 0.000001) {
                failure = 1
            }
        }
    }
    END {
        if (frame_count != 450 || last_yavg > 16.000001) {
            failure = 1
        }
        printf "{\n"
        printf "  \"schema\": \"blAIne-wordmark-luminance-audit-v1\",\n"
        printf "  \"status\": \"%s\",\n", failure ? "FAIL" : "PASS"
        printf "  \"frame_count\": %d,\n", frame_count
        printf "  \"first_yavg\": %.6f,\n", first_yavg
        printf "  \"final_yavg\": %.6f,\n", last_yavg
        printf "  \"maximum_positive_delta\": {\"value\": %.6f, \"frame\": %d},\n", maximum_positive, maximum_positive_frame
        printf "  \"maximum_negative_delta\": {\"value\": %.6f, \"frame\": %d},\n", maximum_negative, maximum_negative_frame
        printf "  \"outside_fade_maximum_absolute_delta\": {\"value\": %.6f, \"frame\": %d, \"limit\": 1.0},\n", nonfade_maximum, nonfade_maximum_frame
        printf "  \"fade_maximum_absolute_delta\": {\"value\": %.6f, \"frame\": %d, \"limit\": 1.5},\n", fade_maximum, fade_maximum_frame
        printf "  \"fade_monotonically_non_increasing\": %s\n", fade_monotonic_failure ? "false" : "true"
        printf "}\n"
        exit failure ? 1 : 0
    }
' "$CSV_PATH" >"$REPORT_PATH"

rm -f -- "$METADATA_PATH"
echo "wordmark luminance audit passed: $REPORT_PATH"
