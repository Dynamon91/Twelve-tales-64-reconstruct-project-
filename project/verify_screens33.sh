#!/bin/bash
set -eo pipefail
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
[[ $(wc -l <index.csv) -eq 33 ]]
while IFS=, read -r n i frame; do
 if [[ "$n" = name ]]; then continue; fi
 ffmpeg -y -v error -i "native/$n.png" -f rawvideo -pix_fmt rgb24 "$tmp/native.rgb"
 "$1" "$2" "$i" | cmp - "$tmp/native.rgb"
 ffmpeg -y -v error -i "large/$n.png" -vf scale=320:180:flags=neighbor -f rawvideo -pix_fmt rgb24 "$tmp/large.rgb"
 cmp "$tmp/native.rgb" "$tmp/large.rgb"
 echo "$n.png matched display $i at native size and after scaling"
done <index.csv
