#!/bin/bash
set -eu
mkdir -p native large
printf 'name,vi_index\n' > index.csv
for pair in 51:01-path 134:02-sign 342:03-river 635:04-field 802:05-teacher 869:06-bow 899:07-conker 1014:08-follow 1477:09-waterfall 1786:10-jump 2266:11-punch 2787:12-lesson-two 3072:13-stomp 4999:14-lesson-three 5133:15-flick 6820:16-lesson-four 7573:17-spin 8664:18-crate 8850:19-nuts 9148:20-ammunition 9270:21-return 9755:22-praise 9910:23-present 9965:24-gift; do
 i=${pair%:*}
 n=${pair#*:}
 printf '%s,%s\n' "$n" "$i" >> index.csv
 "$1" "$2" "$i" | ffmpeg -y -v error -f rawvideo -s 320x180 -pix_fmt rgb24 -i - -frames:v 1 native/"$n".png -vf scale=960:540:flags=neighbor -frames:v 1 large/"$n".png
done
"$1" "$2" 134 342 899 2266 5133 9910 | ffmpeg -y -v error -f rawvideo -s 320x180 -pix_fmt rgb24 -i - -vf 'scale=640:360:flags=neighbor,tile=2x3:padding=4:color=black' -frames:v 1 N64-32-Screenshots.png
