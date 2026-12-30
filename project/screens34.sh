#!/bin/bash
set -eo pipefail
mkdir -p native large
printf 'name,vi_index,source_frame\n' > index.csv
sheet=()
for pair in 80634:01-waterline 80756:02-jump 80981:03-dive 81104:04-coral 81240:05-fish 81536:06-taunt 81822:07-chase 82012:08-passage 82489:09-shore 82687:10-swim 82818:11-rafts 82861:12-grip 82985:13-planks 83059:14-next-grip 83147:15-acorn 83205:16-splash 83537:17-reply 84114:18-below 84449:19-return 84584:20-jump-line 84922:21-underneath 85453:22-deck 85593:23-hold 85744:24-third 85850:25-terrace 85933:26-step 85980:27-ledge 86070:28-top 86401:29-bay 87410:30-dusk 87599:31-beach 87787:32-hill; do
 f=${pair%:*}
 n=${pair#*:}
 i=$(awk -v t="$f" -F, '$1==t{print $3}' shoal_frames.csv)
 test -n "$i"
 printf '%s,%s,%s\n' "$n" "$i" "$f" >>index.csv
 "$1" "$2" "$i" | ffmpeg -y -v error -f rawvideo -s 320x180 -pix_fmt rgb24 -i - -frames:v 1 native/"$n".png -vf scale=960:540:flags=neighbor -frames:v 1 large/"$n".png
 case $f in 81536|82985|83537|85850|86070|87599)sheet+=("$i");;esac
done
"$1" "$2" "${sheet[@]}" | ffmpeg -y -v error -f rawvideo -s 320x180 -pix_fmt rgb24 -i - -vf 'scale=640:360:flags=neighbor,tile=2x3:padding=4:color=black' -frames:v 1 N64-34-Screenshots.png
