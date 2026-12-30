#!/bin/bash
set -eo pipefail
mkdir -p native large
printf 'name,vi_index,source_frame\n' > index.csv
sheet=()
for pair in 77338:01-book 77360:02-lift 77458:03-descent 77485:04-quill 77544:05-desk 77594:06-ribbon 77628:07-gift 77666:08-rainbow 77724:09-page 77932:10-furry-fist 78145:11-glove 78189:12-color 78237:13-riverbank 78345:14-crows 78498:15-return 78566:16-lesson 78792:17-jump 79031:18-crops 79166:19-meadow 79213:20-butterflies 79331:21-bridge 79358:22-present 79366:23-fish 79413:24-dialogue 79456:25-challenge 79559:26-splash 79684:27-coral 79738:28-school 79984:29-dive 80040:30-taunt 80488:31-pursuit 80633:32-waterline; do
 f=${pair%:*}
 n=${pair#*:}
 i=$(awk -v t="$f" -F, '$1==t{print $3}' crossing_frames.csv)
 test -n "$i"
 printf '%s,%s,%s\n' "$n" "$i" "$f" >>index.csv
 "$1" "$2" "$i" | ffmpeg -y -v error -f rawvideo -s 320x180 -pix_fmt rgb24 -i - -frames:v 1 native/"$n".png -vf scale=960:540:flags=neighbor -frames:v 1 large/"$n".png
 case $f in 77594|78189|78498|79331|79413|79738)sheet+=("$i");;esac
done
"$1" "$2" "${sheet[@]}" | ffmpeg -y -v error -f rawvideo -s 320x180 -pix_fmt rgb24 -i - -vf 'scale=640:360:flags=neighbor,tile=2x3:padding=4:color=black' -frames:v 1 N64-33-Screenshots.png
