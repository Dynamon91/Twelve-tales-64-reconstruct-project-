#!/bin/bash
set -eo pipefail
# Supply the RGB converter executable and raw VI dump. The source index
# selects the nearest nominal display interval for each of the 3326 frames.
mapfile -t picks < <(awk -F, 'NR>1{print $3}' crossing_frames.csv)
test "${#picks[@]}" -eq 3326
"$1" "$2" "${picks[@]}" | ffmpeg -y -v error -f rawvideo -s 320x180 -pix_fmt rgb24 -framerate 25 -i - -an -vf scale=960:540:flags=neighbor -c:v libx264 -preset veryfast -crf 13 -pix_fmt yuv420p -movflags +faststart "${3:-N64-33-Gameplay.mp4}"
