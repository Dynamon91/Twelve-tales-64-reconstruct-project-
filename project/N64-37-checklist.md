# Twelve Tales · Nintendo 64 · Build 37

**Second swim and shore approach**

Hold B and tap Start at the opening or gallery to replay from the windmill hill. The water entry comes 95.4 seconds into that route. Hold A and tap Start instead for live control. The fitted camera applies only during replay.

## Visual comparison

| First recording | Build 36 error | Build 37 error | Frames improved |
| --- | ---: | ---: | ---: |
| Entire swim, 90,173–91,218 | 63.083 | 50.124 | 918 of 1,046 |
| Shore approach, 90,778–90,931 | 88.277 | 59.626 | 130 of 154 |
| Frame 90,884 | 118.588 | 54.563 | 1 of 1 |
| Overhead turn, 91,120–91,218 | 67.297 | 67.662 | 53 of 99 |

Mean absolute RGB channel error fell 20.54% across the swim. The measurement uses the central 278 × 180 pixels of a 320 × 180 view, on a scale from 0 to 255. Lower is better. The same recording guided camera adjustment and evaluation. The 260 scheduled views in this section are held between updates. Comparing every source frame does not imply a new render on each frame.

## Provider checklist

- [x] Fit 105 camera samples from the first recording. Test 1,125 combinations of distance, height, vertical framing and heading at each sample. Penalize sudden changes.
- [x] Trace five new materials in last_samples.csv. Project foam around the rafts, rebuild the sloping bank and remove the misplaced waterfall from this swim. Retain the existing live collision coordinates.
- [x] Check all 8,157 ending frames against the recording. The emulator matched the host renderer on 1,844 submitted buffers with maximum display timing deviation of 6.67 ms at nominal 60 Hz. Only 42 active pictures matched the recording exactly.
- [x] Verify the diagnostic screen stays hidden and the ending route stays silent. Rebuild independently from the source and verify the cartridge byte for byte.
- [x] Run host traversal, stationary spin and 60,000 mixed input tests.
- [ ] Correct the entry at 90,192 and the overhead turn. Error rose 0.54% over the last 99 frames. Refine the foam boundary, underwater lighting and fish placement.
- [ ] Investigate the largest remaining ending mismatch at 92,703 in the barn. Continue character proportions, animation, lighting and full 3D geometry. Flat sampled elements remain. Keep previews private.
- [ ] Review opening and reward audio for residual speech and noise. Defer the second recording, sound mapping and any additional level connections until primary footage review is complete.
- [ ] Verify on physical Nintendo 64 hardware.

## Reproduction

Follow the root README for the cartridge build. From project/, run `bash swim_fit.sh "$FIRST"` with FIRST set to the primary recording path. The fitter needs FFmpeg, GCC, Python 3 and NumPy. Run `python3 swim_compare.py` to recreate swim_changes.csv from the Build 36 baseline and the current emulator measurements. See last_report.csv for all sections and last_verification.txt for timing.

**ROM SHA-256**

`5a4ec33574ebd1878029b5675525141d685f9085fcee373984a35dff0a3f81ba`
