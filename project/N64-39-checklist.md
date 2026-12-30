# Twelve Tales · Nintendo 64 · Build 39

## First crate impact

Hold C-Down and B, then tap Start to watch the barn route. Use C-Down and A with Start for live control. The first crate breaks at frame 92,704 in the primary recording. The timed replay uses the same trigger and adds the brief floor illumination immediately before it. Live controls and crate collision volumes retain their Build 38 settings.

| First recording | Build 38 error | Build 39 error |
| --- | ---: | ---: |
| 92577–92913 | 53.78 | 52.532 |
| 92577–92693 | 55.675 | 54.819 |
| 92694–92713 | 58.563 | 51.921 |
| 92714–92834 | 50.84 | 49.292 |
| 92835–92913 | 54.264 | 54.264 |
| 92703–92703 | 117.291 | 77.284 |

The comparison measures mean absolute RGB channel error out of 255 in the central 278 × 180 pixels. Lower is better. Across the 337 frames, 108 improved, 27 got worse and 202 stayed equal at the reported precision. The first recording guided both fitting and evaluation. Measurements outside this interval stayed unchanged across the rest of the 8,157-frame ending.

## Provider checklist

- [x] Compare 88,400 candidate views across 85 sample times. Retain the adjusted camera during the approach to the first jump and around the landing. Keep the prior framing for the second jump after the wider fit increased error.
- [x] Render the view after the impact in advance during a longer hold at the top of the jump. Reuse the entry buffer. The emulator measured 0.0 ms of deviation on the flash and -6.67 ms on the first break against the nominal schedule.
- [x] Compare all 1,844 submitted emulator buffers against host output. Check the diagnostic interval and silence on the ending route.
- [x] Verify traversal, stationary spin and 60,000 mixed controller inputs. Build the cartridge twice and compare the resulting bytes.
- [ ] Refine the lighting gradient, box debris, pumpkin movement, character poses and second jump. The renderer still mixes projected meshes with sampled flat elements.
- [ ] Check the camera near 93,485 and the underwater entry near 90,192. Continue primary footage review before using recording two or assigning new level connections.
- [ ] Verify older audio for human speech and noise. Test on a physical Nintendo 64. Keep screenshots unpublished until the models and scene composition are close to the recording.

## Verification

Follow the root README for build instructions. From project/, run `bash impact_fit.sh "$FIRST"` with FIRST set to the primary recording path to reproduce the fitted camera table. This requires FFmpeg, GCC, Python 3 and NumPy. Run `python3 impact_compare.py` to recreate the measurements from the two sets of recorded errors. The visual event log is in last_events.csv and the per-view timing data is in last_timing.csv.

**ROM SHA-256**

`93122cec2efed85b0a017ed88c284a62fb7ce6d0ceaa6902ea03503c67dab595`
