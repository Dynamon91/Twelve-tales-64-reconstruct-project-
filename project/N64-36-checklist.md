# Twelve Tales · Nintendo 64 · Build 36

**Barn camera and floor geometry**  
This build revises the interior reached through the blue door. The playable route, four crate triggers and room connections retain their previous coordinates. The replay camera uses the first recording only. The second recording remains deferred.

## Check the changes

During the opening or gallery, hold C-Down and A, then tap Start to play inside the barn. Use C-Down and B with Start to watch the recorded path. Press Start to exit. To replay from the windmill hill, hold B and tap Start.

| Interior measurement | Build 35 | Build 36 |
| --- | ---: | ---: |
| Mean absolute RGB channel error out of 255 | 70.942 | 59.518 |
| Scheduled barn pictures | 456 | 477 |
| Reference frames compared | 1,854 | 1,854 |

Average error fell by **16.1%**. Of the 1,854 paired frames, 1,641 improved, 209 got worse and 4 stayed equal at the recorded precision. These measurements use the central 278 × 180 pixels after scaling both pictures to 320 × 180. The same recording guided camera adjustment and evaluation, so this measures agreement with that recording only.

The full ending replay matched the host renderer on all 1,844 submitted buffers. The greatest difference from the chosen display schedule was 6.67 ms. Across the 54 named visual events the maximum was 6.67 ms. Timing measurements use the emulator's nominal 60 Hz display clock. Physical hardware remains untested.

## Provider checklist

- [x] Fit camera distance, height, vertical framing and heading at 115 points. Compare 1,125 possible views per point and penalize sudden changes between adjacent points.
- [x] Replace the single paved floor surface with smaller projected sections. Add a narrow strip at the wall base and reduce foreground crate obstruction.
- [x] Adjust redraws around the pumpkin and rafters. Compare the full ending with the original first recording and check the clean hold over the diagnostic display.
- [x] Rebuild the ROM independently. Verify the input banks, live movement, stationary spins and 60,000 mixed control inputs.
- [ ] Correct close-up clipping near crate impacts and align the rafters and rear wall across more angles. The camera fit does not resolve hidden geometry.
- [ ] Improve the second swim, especially the camera near frame 90,884. Continue character mesh and animation work before publishing previews.
- [ ] Verify music, effects and voice exclusion. The ending remains silent and the older filtered sound is unchanged. Check the second recording only after the remaining primary footage work.

## Reproduction

Run the build steps in the top-level README. From the project directory, `bash barn_fit.sh "$FIRST"` regenerates the camera track from the original first recording and compares it with the checked-in header. Set FIRST to the recording path. The fitter uses FFmpeg, GCC, Python 3 and NumPy. Its 129,375 candidate renders stay outside the cartridge.

The emulator setup is in the historical technical notes. Run `bash replay35.sh "$FIRST"` in an isolated test directory to regenerate the ending data, then `python3 barn_compare.py` for the paired measurements. The replay script also generates private test images and video. Those exports are excluded from this package. The filenames of the existing test scripts retain their original numbers.

**ROM SHA-256**  
`b5b9457ebf53bfb9176d1b2d11b766845ab41c6c776ff0d477cad4a69678c355`
