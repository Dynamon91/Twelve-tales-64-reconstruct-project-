#!/bin/sh
set -eu
sh test33.sh
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
for t in shoal_replay shoal_live_check; do
 gcc -O1 -fno-strict-aliasing -fsanitize=address,undefined -fno-sanitize-recover=all -no-pie "$t.c" -o "$tmp/$t"
 ASAN_OPTIONS=detect_leaks=0 "$tmp/$t" check 2>&1
done
