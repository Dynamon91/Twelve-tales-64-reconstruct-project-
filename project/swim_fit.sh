#!/bin/bash
# Give the path to the primary recording. Recompute the table without overwriting it.
set -euo pipefail
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
test "$(sha256sum "$1" |cut -d' ' -f1)" = 75b401ff645fe17a7f91193f539456298e0a35fe759a1dcb6223c664d334acd3
ffmpeg -v error -ss 3606.92 -i "$1" -frames:v 1046 -vf 'scale=320:180:flags=lanczos:in_color_matrix=bt709' -pix_fmt rgb24 -f rawvideo "$tmp/swim.rgb"
gcc -O3 -fno-strict-aliasing swim_search.c -o "$tmp/search"
"$tmp/search" "$tmp/swim.rgb" > "$tmp/costs"
python3 swim_solve.py "$tmp/costs" "$tmp/table.h"
cmp "$tmp/table.h" swim_track.h
