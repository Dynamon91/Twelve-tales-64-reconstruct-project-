#!/bin/bash
set -eo pipefail
mkdir -p native large
printf 'name,vi_index,source_frame\n' > index.csv
sheet=()
for pair in 87788:01-windmill 87855:02-crops 88184:03-flowers 88360:04-signpost 88536:05-path 88712:06-target 89152:07-hive 89328:08-bees 89540:09-visitor 89680:10-stream 89856:11-bridge 90084:12-waterfall 90276:13-underwater 90756:14-raft 91140:15-beach 91498:16-pad 91572:17-bounce 91796:18-grate 92064:19-barn 92097:20-entrance 92148:21-interior 92343:22-crates 92616:23-landing 92711:24-fragments 93201:25-pumpkin 93630:26-climb 93942:27-present 94139:28-desk 94351:29-rainbow 94500:30-barn-page 94962:31-practice-page 95944:32-restart; do
 f=${pair%:*}
 n=${pair#*:}
 i=$(awk -v t="$f" -F, '$1==t{print $3}' last_frames.csv)
 test -n "$i"
 printf '%s,%s,%s\n' "$n" "$i" "$f" >>index.csv
 "$1" "$2" "$i" | ffmpeg -y -v error -f rawvideo -s 320x180 -pix_fmt rgb24 -i - -frames:v 1 native/"$n".png -vf scale=960:540:flags=neighbor -frames:v 1 large/"$n".png
 case $f in 88360|88712|89152|90276|92616|93942)sheet+=("$i");;esac
done
"$1" "$2" "${sheet[@]}" | ffmpeg -y -v error -f rawvideo -s 320x180 -pix_fmt rgb24 -i - -vf 'scale=640:360:flags=neighbor,tile=2x3:padding=4:color=black' -frames:v 1 N64-35-Screenshots.png
