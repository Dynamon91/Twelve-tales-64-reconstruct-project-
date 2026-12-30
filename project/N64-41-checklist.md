# Twelve Tales · Nintendo 64 · Build 41

## Pumpkin geometry and movement

Hold C-Down and B, then tap Start to watch the barn replay. Hold C-Down and A with Start for live control. Both modes use a new eight-lobed pumpkin mesh with a tapered stem. The replay estimates its position, scale and orientation from the first recording between frames 92,854 and 93,365. The pumpkin disappears behind the lower crate during part of the jump. Live play continues to use the previous movement rules.

| Region | Build 40 error | Build 41 error | Frames improved |
| --- | ---: | ---: | ---: |
| Visible pumpkin crops | 74.990 | 68.453 | 315 of 458 |
| Active picture across the tracked sequence | 46.819 | 46.994 | 27 of 512 |
| Active picture across the wider barn interval | 58.134 | 57.821 | 511 of 1,069 |

Mean absolute RGB error uses a 0–255 scale. Lower is better. The active picture excludes the capture margins. The crop test compares equal regions in both builds, centered on the measured track with sides equal to the estimated diameter. It skips occlusion and crops with less than half the expected width or height. The regions also contain background pixels. The same source guided fitting and evaluation. The 8.72% reduction in crop error applies to this object region only.

## Provider checklist

- [x] Replace the flat pumpkin in the corner shot. Map the front and back from frames 93,190 and 93,270. Reuse the earlier material bank space.
- [x] Vary the projected contact shadow with height and compress the body at contact. Preserve the existing live interaction rules.
- [x] Spread three close-up updates across 12 source ticks. This removes one submitted view and keeps the duration unchanged. The maximum display deviation fell from 36.67 ms in the first test to 6.67 ms in the final emulator pass.
- [x] Match 1,843 emulator buffers against host output. Compare all 8,157 ending frames and verify that measured frames outside the wider interval stayed unchanged. Confirm two identical cartridge builds, 1,120 live render checks and 60,000 mixed inputs.
- [ ] Refine the angles and contact shadows where the pumpkin crosses the character. The tracked replay estimates depth from apparent diameter. The broader scene still includes flat artwork.
- [ ] Revisit the later crate close-up around 93,485, character poses and lighting. Keep previews private.
- [ ] Verify older audio for human speech and noise. The ending remains silent. Review the second recording after finishing primary footage work. Test on a physical Nintendo 64.

## Reproduction

Follow the root README for a standard build. Run `python3 gourd_compare.py` from project/ for the active-picture comparison. For the crop comparison, compile and run `last_replay.c` in each restored build, saving standard output as a separate raw file. Keep each matching last_schedule.csv. Use the same first recording to generate the reference.

```sh
ffmpeg -v error -ss 3714.16 -i "$FIRST" -frames:v 512 -vf 'scale=320:180:flags=lanczos:in_color_matrix=bt709' -pix_fmt rgb24 -f rawvideo ref.rgb
python3 gourd_detail.py ref.rgb "$OLD_SCHEDULE" "$OLD_DUMP" last_schedule.csv "$NEW_DUMP"
```

The previous camera fit scripts describe their respective builds. Use the corresponding archived revision to reproduce an earlier camera fit.

**ROM SHA-256**

`abd2c6b4fdceaae7ebe2b0a78434b7db99e1b2fe12aba032b935614dbb820aed`
