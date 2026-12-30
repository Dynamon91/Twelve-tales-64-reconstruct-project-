# Twelve Tales · Nintendo 64 · Build 44

## Side view and landing motion

Hold C-Down and B, then tap Start to watch the barn replay. The revised sequence spans frames 93,366–93,557 of the first recording. Watch the character pass behind the box and jump under the rafters. The eye now covers a wider part of the head and the muzzle is shorter. Frames 93,474–93,557 use separate airborne leg positions and upper body flexion around both landings. Live controls and collisions are unchanged.

| Frames | Build 43 error | Build 44 error | Improved |
| --- | ---: | ---: | ---: |
| 93366–93557 | 57.621 | 56.988 | 120 |
| 93366–93437 | 56.83 | 56.83 | 36 |
| 93438–93473 | 45.415 | 45.41 | 9 |
| 93474–93497 | 68.998 | 68.266 | 16 |
| 93498–93557 | 61.341 | 59.615 | 59 |
| 93474–93557 | 63.529 | 62.087 | 75 |
| 93492–93503 | 67.982 | 66.625 | 11 |
| 93530–93540 | 64.144 | 63.133 | 11 |

The central 278 × 180 pixels were compared using mean absolute RGB channel error on a 0–255 scale. Lower is better. Across 192 source frames, 120 improved and 46 got worse. The same primary recording guided the pose estimates and evaluation. The reduction of 1.1% applies to this sequence only.

## Provider checklist

- [x] Evaluate 31,500 combinations of foot position, projected height and flexion at 28 sample times. Penalize sudden changes between adjacent samples and check that the fitted table can be regenerated.
- [x] Preserve the display schedule and crate camera. Adjust only the timed character rendering.
- [x] Compare all 8,157 ending frames. The revised sequence uses 53 submitted views. The close-up uses six updates in 24 ticks to keep the impact on time. Measurements outside the revised interval remained identical. The emulator matched 1,841 submitted buffers with maximum schedule deviation of 6.67 ms.
- [x] Check full framebuffer coverage on all 192 interpolated poses. Verify identical ROM builds, 1,120 live render checks and 60,000 mixed controller inputs.
- [ ] Check the remaining differences in the face, tail direction, foot contact and occlusion at the crate edge. The shot uses separate projections for the character and the crate. The back wall still uses a flat texture. A continuous 3D room and exact camera path remain unresolved.
- [ ] Review the later climb and the crate impact. Keep screenshots private until the models and composition closely match the recording.
- [ ] Verify older audio for human speech and noise. The ending remains silent. Review the second recording after the primary footage. Test on a physical Nintendo 64.

## Reproduction

Follow the root README for the cartridge build. In the private source archive run `python3 pose_compare.py` from project/ for the paired measurements. Compile loft_check.c with host GCC to test every interpolated pose. Run `bash pose_fit.sh "$FIRST"` to reproduce the pose track from the original first recording with GCC, FFmpeg and NumPy. See profile_face.h for the profile geometry and rafter.h for the shot. The older box_fit.sh targets Build 43. See the private last_timing.csv for the individual display changes.

**ROM SHA-256**

`9a12c9033481c5ad54a5d11b76037b5da22d0bb1c43e7fa0b1c9637a7c8c5939`
