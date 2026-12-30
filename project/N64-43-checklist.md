# Twelve Tales · Nintendo 64 · Build 43

## Profile and foreground crate

Hold C-Down and B, then tap Start to watch the barn replay. The revised sequence spans frames 93,366–93,557 of the first recording. Watch the character pass behind the box and jump under the rafters. The eye uses part of the existing face texture. The cheek, muzzle and nose use additional geometry. Floor sampling now accounts for distance from the back wall. Live controls and collisions are unchanged.

| Frames | Build 42 error | Build 43 error | Improved |
| --- | ---: | ---: | ---: |
| 93366–93557 | 64.855 | 57.621 | 149 |
| 93366–93437 | 57.819 | 56.83 | 47 |
| 93438–93473 | 67.063 | 45.415 | 36 |
| 93474–93497 | 78.07 | 68.998 | 23 |
| 93498–93557 | 66.687 | 61.341 | 43 |
| 93485–93485 | 75.698 | 64.878 | 1 |

The central 278 × 180 pixels were compared using mean absolute RGB channel error on a 0–255 scale. Lower is better. Across 192 source frames, 149 improved and 43 got worse. The same primary recording guided the pose estimates and evaluation. The reduction of 11.15% applies to this sequence only.

## Provider checklist

- [x] Evaluate 54,000 combinations of box distance, horizontal offset, vertical offset and heading over 48 sample times. Penalize sudden changes between adjacent views.
- [x] Correct the post crossing and beam edge. Adjust the visible tail position and the silhouette behind the crate. Keep the existing frame schedule.
- [x] Compare all 8,157 ending frames. The revised sequence uses 53 submitted views. The close-up uses six updates in 24 ticks to keep the impact on time. Measurements outside the revised interval remained identical. The emulator matched 1,841 submitted buffers with maximum schedule deviation of 6.67 ms.
- [x] Check full framebuffer coverage on all 192 interpolated poses. Verify identical ROM builds, 1,120 live render checks and 60,000 mixed controller inputs.
- [ ] Refine the eye placement, limb poses, depth at the crate edge and landing. The shot uses separate projections for the character and the crate. The back wall still uses a flat texture. A continuous 3D room and exact camera path remain unresolved.
- [ ] Review the later climb and the crate impact. Keep screenshots private until the models and composition closely match the recording.
- [ ] Verify older audio for human speech and noise. The ending remains silent. Review the second recording after the primary footage. Test on a physical Nintendo 64.

## Reproduction

Follow the root README for the cartridge build. The public CSV files are from Build 42. To reproduce the new comparisons, run `python3 box_compare.py` from project/ in the private Build 43 source archive, which includes the matching baseline and replay data. Compile loft_check.c with host GCC to test every interpolated pose. Run `bash box_fit.sh "$FIRST"` to reproduce the box track from the original first recording with GCC, FFmpeg and NumPy. See profile_face.h for the profile geometry and rafter.h for the shot. The private archive contains the per-view timing log.

**ROM SHA-256**

`4e7b3cf970634be734b35408ec16dae9d79d96df5c8bdb0bf8168079991184a8`
