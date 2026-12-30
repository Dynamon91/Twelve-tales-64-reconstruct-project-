#!/bin/sh
set -eu
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
for t in test_motion brook_check basin_check lesson3_check hill_check glen_check glen_live_check; do
 gcc -O1 -fno-strict-aliasing -fsanitize=address,undefined -fno-sanitize-recover=all -no-pie "$t.c" -o "$tmp/$t"
 ASAN_OPTIONS=detect_leaks=0 "$tmp/$t"
done
