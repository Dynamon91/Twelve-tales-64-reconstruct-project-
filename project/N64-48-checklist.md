# Twelve Tales · Nintendo 64 · Build 48

## Barn replay

Hold C-Down and B, then tap Start. Watch the character turn toward the camera beside the crate, then turn away to jump. The head and shoulders now use separate angles across 13 displayed poses in frames 93,490–93,530. Two mirrored eye surfaces use one eye sampled from frame 93,498 of the primary recording. The cheeks, jaw, nose, ears and shoes use separate geometry. These adjustments apply to the timed replay only. Ground contact remains an estimate from the camera view.

| First recording | Build 47 error | Build 48 error | Improved | Worse | Unchanged |
| --- | ---: | ---: | ---: | ---: | ---: |
| 93366–93557 | 55.968 | 55.74 | 36 | 5 | 151 |
| 93490–93530 | 63.127 | 62.062 | 36 | 5 | 0 |
| 93490–93497 | 69.668 | 69.5 | 4 | 4 | 0 |
| 93498–93506 | 59.157 | 57.298 | 9 | 0 | 0 |
| 93507–93530 | 62.435 | 61.37 | 23 | 1 | 0 |
| 93498–93498 | 60.826 | 60.245 | 1 | 0 | 0 |

The first row covers all 192 frames. The remaining rows include overlapping detail windows. Mean absolute RGB channel error in the central 278 × 180 pixels fell by 0.41% on the 0–255 scale for this shot. The same footage guided fitting and measurement. This measures the full scene and cannot establish the exact shape of an individual limb.

The eye texture is mirrored and the lighting remains baked into the materials. The angle of the tail, the distance between the shoes, and the background at touchdown still differ from the recording.

## Provider checklist

- [x] Rebuild the eye texture from the first recording and fit the poses over the turn. Verify identical outputs on a second pass.
- [x] Check all 192 poses for full framebuffer coverage, run 1,120 live render checks and exercise 60,000 mixed controller inputs.
- [x] Compare 8,157 ending frames and confirm unchanged results outside the shot. Verify 1,841 submitted buffers in the emulator. Maximum schedule deviation was 6.67 ms.
- [x] Build the ROM twice and compare every byte.
- [ ] Review remaining regressions and contact shadows. Unify the crate and character cameras and replace the flat back wall with verified room geometry.
- [ ] Review the climb and box break. Share comparison images in chat only until visual fidelity is sufficient for GitHub.
- [ ] Check older audio for speech and external noise. The ending is silent. Review the second recording after the primary footage. Test on a physical Nintendo 64.

## Reproduction

Follow the root README for the cartridge build. From project/ run `bash pivot48_fit.sh "$FIRST"` with the primary recording, GCC, FFmpeg and NumPy. In the private archive run `python3 pivot48_compare.py` for the table above. Earlier coat, contact, pose and box fitting scripts target their respective historical builds.

**ROM SHA-256**

`3b4e4a04a8fa4a6c1ac1033aaf476edc023d9059786ccb31a94a3e7e9d321b6e`
