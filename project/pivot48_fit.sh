#!/bin/bash
# Give the path to the primary recording. Recompute the table without overwriting it.
set -euo pipefail
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
test "$(sha256sum "$1" |cut -d' ' -f1)" = 75b401ff645fe17a7f91193f539456298e0a35fe759a1dcb6223c664d334acd3
ffmpeg -v error -ss 3734.64 -i "$1" -frames:v 192 -vf 'scale=320:180:flags=lanczos:in_color_matrix=bt709' -pix_fmt rgb24 -f rawvideo "$tmp/barn.rgb"
gcc -O2 pivot48_sample.c -o "$tmp/sample"
"$tmp/sample" < "$tmp/barn.rgb" > "$tmp/pivot48_eye.h"
cmp "$tmp/pivot48_eye.h" pivot48_eye.h
gcc -O3 -fno-strict-aliasing pivot48_search.c -o "$tmp/search"
"$tmp/search" "$tmp/barn.rgb" > "$tmp/table.h"
cmp "$tmp/table.h" pivot48_track.h
