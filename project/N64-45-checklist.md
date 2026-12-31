# Twelve Tales · Nintendo 64 · Build 45

## Barn replay

Hold C-Down and B, then tap Start. Watch the tail as the character turns beside the crate and lands under the rafters. The mesh can now extend away from the camera. The foot position and stride vary independently of the tail angle. These adjustments apply to the timed replay only. Ground contact remains an estimate from the camera view.

| First recording | Build 44 error | Build 45 error | Improved | Worse | Unchanged |
| --- | ---: | ---: | ---: | ---: | ---: |
| 93366–93557 | 56.988 | 56.539 | 143 | 35 | 14 |
| 93366–93437 | 56.83 | 56.604 | 47 | 17 | 8 |
| 93438–93473 | 45.41 | 45.106 | 35 | 1 | 0 |
| 93474–93497 | 68.266 | 66.883 | 19 | 5 | 0 |
| 93498–93557 | 59.615 | 59.182 | 42 | 12 | 6 |
| 93474–93557 | 62.087 | 61.382 | 61 | 17 | 6 |
| 93492–93503 | 66.625 | 65.126 | 9 | 3 | 0 |
| 93530–93540 | 63.133 | 62.916 | 9 | 2 | 0 |

The first row covers all 192 frames. The remaining rows include overlapping detail windows. Mean absolute RGB channel error in the central 278 × 180 pixels fell by 0.79% on the 0–255 scale for this shot. The same footage guided fitting and measurement. This measures the full scene and cannot establish the exact shape of an individual limb.

## Provider checklist

- [x] Score 405 combinations at each of 53 display updates against all three or four source frames held by that view. Penalize sudden changes between poses. Repeat the fit and verify identical output.
- [x] Check all 192 poses for full framebuffer coverage, run 1,120 live render checks and exercise 60,000 mixed controller inputs.
- [x] Compare 8,157 ending frames and confirm unchanged results outside the shot. Verify 1,841 submitted buffers in the emulator. Maximum schedule deviation was 6.67 ms.
- [x] Build the ROM twice and compare every byte.
- [ ] Review remaining regressions and contact shadows. Unify the crate and character cameras and replace the flat back wall with verified room geometry.
- [ ] Review the climb and box break. Keep screenshots private until the models closely match the recording.
- [ ] Check older audio for speech and external noise. The ending is silent. Review the second recording after the primary footage. Test on a physical Nintendo 64.

## Reproduction

Follow the root README for the cartridge build. From project/ run `bash tail_fit.sh "$FIRST"` with the primary recording, GCC, FFmpeg and NumPy. In the private archive run `python3 tail_compare.py` for the table above. Earlier pose and box fitting scripts target their respective historical builds.

**ROM SHA-256**

`042c72e8cf191d2ed3fd7c52ec550cb02817e31bd5f833ac03cdd3ec52e0d75b`
