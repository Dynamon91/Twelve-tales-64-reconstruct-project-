# Twelve Tales · Nintendo 64 · Build 40

## Barn corner and landing

Hold C-Down and B, then tap Start to watch the barn replay. Hold C-Down and A with Start for live control. In the first recording the lower box remains intact at frame 92,906 and during the subsequent pan. Build 39 incorrectly removed it and drew debris. The replay now records a landing. The gift still appears on its recorded cue. The four-crate condition in live play remains unverified.

| Source frames | Build 39 error | Build 40 error | Improved |
| --- | ---: | ---: | ---: |
| 92,780–92,937 | 52.842 | 48.841 | 122 of 158 |
| 92,780–92,834 | 51.016 | 45.394 | 46 of 55 |
| 92,835–92,889 | 53.814 | 50.185 | 48 of 55 |
| 92,890–92,937 | 53.819 | 51.252 | 28 of 48 |

Average absolute channel error fell 7.57% on the central 278 × 180 pixels. Lower is better on this 0–255 scale. The same video guided fitting and evaluation. Error increased on 36 frames, including 92,906 where it rose from 54.178 to 55.900. The correction preserves the observed event while the character, pumpkin and camera still need closer alignment.

## Provider checklist

- [x] Rebuild the corner using local 3D geometry for the walls, beams, post and two crates. Sample plaster from frame 92,780. Retain the existing live map.
- [x] Fit 40 camera samples using 41,600 candidates. Compare all 158 source frames against the previous build. All 39 changed replay views fall within this shot.
- [x] Remove the unsupported break from the replay and sound review list. Keep the ending silent. Leave the second recording deferred.
- [x] Match 1,844 emulator buffers against host output. Maximum deviation from the nominal display schedule was 6.67 ms. Rebuild independently and compare both ROMs byte for byte.
- [x] Run 1,120 live render checks and 60,000 mixed controller inputs.
- [ ] Refine the landing, contact shadows, upper crate, pumpkin depth and camera transition. The door, dust and pumpkin still use flat sampled artwork.
- [ ] Review the later barn sequence near 93,485. Verify the gift trigger before changing the playable puzzle.
- [ ] Review older audio for human speech. Test on a physical Nintendo 64. Keep screenshots private until the models and scenes closely match the recording.

## Verification

Follow the root README for the cartridge build. From project/, run `bash corner_fit.sh "$FIRST"` to regenerate the camera track from the first recording. This requires FFmpeg, GCC, Python 3 and NumPy. Run `python3 corner_compare.py` to recreate the measurements. The event log is in last_events.csv.

**ROM SHA-256**

`99aad82ee9feff0cc7591aa6ffe4cbd26790946ee1bce6fc3ae65a95dc19d6cf`
