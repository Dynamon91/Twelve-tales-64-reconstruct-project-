# Twelve Tales · Nintendo 64 · Build 47

## Barn replay

Hold C-Down and B, then tap Start. Watch the tail as the character turns beside the crate and lands under the rafters. Two small color maps use interior samples from frames 93,366 and 93,486 of the first recording. The profile tail uses the ring position to map the fur across its width. The bright tip turns out of view during the close jump, where only the red part of the map is sampled. The feet move forward and upward during that jump. These adjustments apply to the timed replay only. Ground contact remains an estimate from the camera view.

| First recording | Build 46 error | Build 47 error | Improved | Worse | Unchanged |
| --- | ---: | ---: | ---: | ---: | ---: |
| 93366–93557 | 56.304 | 55.968 | 177 | 15 | 0 |
| 93366–93437 | 56.495 | 56.298 | 68 | 4 | 0 |
| 93438–93473 | 44.971 | 44.732 | 36 | 0 | 0 |
| 93474–93497 | 66.196 | 65.598 | 16 | 8 | 0 |
| 93498–93557 | 58.919 | 58.46 | 57 | 3 | 0 |
| 93474–93557 | 60.998 | 60.5 | 73 | 11 | 0 |
| 93492–93503 | 64.942 | 64.267 | 11 | 1 | 0 |
| 93530–93540 | 62.799 | 62.339 | 11 | 0 | 0 |

The first row covers all 192 frames. The remaining rows include overlapping detail windows. Mean absolute RGB channel error in the central 278 × 180 pixels fell by 0.6% on the 0–255 scale for this shot. The same footage guided fitting and measurement. This measures the full scene and cannot establish the exact shape of an individual limb.

The color maps contain baked shading. The head still faces the camera too often and the feet remain too close together in the jump. The tail tip visibility is keyed to the shot. A continuous lighting model and physical occlusion remain open.

## Provider checklist

- [x] Regenerate both material maps and refit the pose offsets at 53 display updates. Verify identical outputs on a second pass.
- [x] Check all 192 poses for full framebuffer coverage, run 1,120 live render checks and exercise 60,000 mixed controller inputs.
- [x] Compare 8,157 ending frames and confirm unchanged results outside the shot. Verify 1,841 submitted buffers in the emulator. Maximum schedule deviation was 6.67 ms.
- [x] Build the ROM twice and compare every byte.
- [ ] Review remaining regressions and contact shadows. Unify the crate and character cameras and replace the flat back wall with verified room geometry.
- [ ] Review the climb and box break. Share comparison images in chat only until visual fidelity is sufficient for GitHub.
- [ ] Check older audio for speech and external noise. The ending is silent. Review the second recording after the primary footage. Test on a physical Nintendo 64.

## Reproduction

Follow the root README for the cartridge build. From project/ run `bash coat_fit.sh "$FIRST"` with the primary recording, GCC, FFmpeg and NumPy. In the private archive run `python3 coat_compare.py` for the table above. Earlier contact, pose and box fitting scripts target their respective historical builds.

**ROM SHA-256**

`d79a078f96be21918fe2df1a13e6863b73f986136e58e52d4dfb69a59558df4c`
