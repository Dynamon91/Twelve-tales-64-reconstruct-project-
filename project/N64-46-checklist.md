# Twelve Tales · Nintendo 64 · Build 46

## Barn replay

Hold C-Down and B, then tap Start. Watch the tail as the character turns beside the crate and lands under the rafters. The fitter now measures each held frame separately. It first adjusts tail angle, depth, foot height and stride, then tries horizontal offsets and scale where the earlier builds disagree. These adjustments apply to the timed replay only. Ground contact remains an estimate from the camera view.

| First recording | Build 45 error | Build 46 error | Improved | Worse | Unchanged |
| --- | ---: | ---: | ---: | ---: | ---: |
| 93366–93557 | 56.539 | 56.304 | 167 | 1 | 24 |
| 93366–93437 | 56.604 | 56.495 | 59 | 0 | 13 |
| 93438–93473 | 45.106 | 44.971 | 36 | 0 | 0 |
| 93474–93497 | 66.883 | 66.196 | 18 | 1 | 5 |
| 93498–93557 | 59.182 | 58.919 | 54 | 0 | 6 |
| 93474–93557 | 61.382 | 60.998 | 72 | 1 | 11 |
| 93492–93503 | 65.126 | 64.942 | 7 | 1 | 4 |
| 93530–93540 | 62.916 | 62.799 | 10 | 0 | 1 |

The first row covers all 192 frames. The remaining rows include overlapping detail windows. Mean absolute RGB channel error in the central 278 × 180 pixels fell by 0.41% on the 0–255 scale for this shot. The same footage guided fitting and measurement. This measures the full scene and cannot establish the exact shape of an individual limb.

Against Build 44, 184 frames improved and eight were unchanged. All 35 earlier regressions now score better than Build 44. Against Build 45, frame 93,493 still has a higher error. It shares a pose with frames 93,490–93,492. The comparison measures pixel differences, not joint accuracy.

## Provider checklist

- [x] Compare every pose with Build 44 and Build 45 using full channel sums at each of 53 display updates. Verify the fit by regenerating the table.
- [x] Check all 192 poses for full framebuffer coverage, run 1,120 live render checks and exercise 60,000 mixed controller inputs.
- [x] Compare 8,157 ending frames and confirm unchanged results outside the shot. Verify 1,841 submitted buffers in the emulator. Maximum schedule deviation was 6.67 ms.
- [x] Build the ROM twice and compare every byte.
- [ ] Review remaining regressions and contact shadows. Unify the crate and character cameras and replace the flat back wall with verified room geometry.
- [ ] Review the climb and box break. Share comparison images in chat only until visual fidelity is sufficient for GitHub.
- [ ] Check older audio for speech and external noise. The ending is silent. Review the second recording after the primary footage. Test on a physical Nintendo 64.

## Reproduction

Follow the root README for the cartridge build. From project/ run `bash contact_fit.sh "$FIRST"` with the primary recording, GCC, FFmpeg and NumPy. In the private archive run `python3 contact_compare.py` for the table above. Earlier pose and box fitting scripts target their respective historical builds.

**ROM SHA-256**

`432ee5b3bf598332c5c71e066d6696693b0c5e135549a2c2b43dcbc906a6c960`
