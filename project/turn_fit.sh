#!/bin/bash
# Give the path to the primary recording. Recompute the table without overwriting it.
set -euo pipefail
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
test "$(sha256sum "$1" |cut -d' ' -f1)" = 75b401ff645fe17a7f91193f539456298e0a35fe759a1dcb6223c664d334acd3
ffmpeg -v error -ss 3644.8 -i "$1" -frames:v 99 -vf 'scale=320:180:flags=lanczos:in_color_matrix=bt709' -pix_fmt rgb24 -f rawvideo "$tmp/turn.rgb"
gcc -O3 -fno-strict-aliasing turn_search.c -o "$tmp/search"
"$tmp/search" "$tmp/turn.rgb" > "$tmp/costs"
python3 turn_solve.py "$tmp/costs" "$tmp/table.h"
cmp "$tmp/table.h" turn_track.h
