# Twelve Tales · Nintendo 64 · Build 38

## The overhead shoreline turn

Hold B and tap Start at the opening or gallery. The camera reaches the shoreline about 133.28 seconds into the windmill replay. The revised shot covers frames 91,120–91,218 of the first supplied recording. Live play retains the previous bank collision and camera behavior.

| Measurement | Build 37 | Build 38 |
| --- | ---: | ---: |
| Mean absolute channel error out of 255 | 67.662 | 53.265 |
| Source frames compared | 99 | 99 |

Error fell by 21.28%. Of 99 frames, 75 improved and 24 got worse. Both fitting and evaluation use the same video. The comparison excludes side margins and measures the central 278 × 180 pixels. Replay holds 24 rendered views across these 99 source frames.

## Provider checklist

- [x] Build a curved beach cross section from textured triangles. Apply the same downward rotation to the character and the terrain before projection.
- [x] Compare 78,000 camera and bank combinations over 25 sample times. Limit close-ups and keep the bank under the character.
- [x] Compare all 8,157 ending frames against recording one. Verify all 1,844 submitted buffers against the emulator and confirm a maximum timing difference of 6.67 ms relative to the chosen schedule.
- [x] Check traversal, stationary spin, 1,120 live renders and 60,000 mixed controller inputs. Build twice and compare the resulting ROMs byte for byte.
- [ ] Refine the direction of the jump, the shoreline vegetation, the raft at the edge of the shot, water motion and the bright rock face. The replay approximates camera motion and the shoreline shape. It does not establish a new playable level connection.
- [ ] Revisit the barn at frame 92,703. Continue the character mesh, animation, lighting and remaining flat elements before releasing screenshots.
- [ ] Review opening and reward audio for speech and external noise. The ending stays silent. Keep recording two deferred until primary footage review is complete.
- [ ] Test on physical Nintendo 64 hardware.

## Verification

Follow the root README to build. From project/, run `bash turn_fit.sh "$FIRST"` with FIRST set to the first recording path to regenerate and check the table. The fitter uses FFmpeg, GCC, NumPy and Python 3. Run `python3 turn_compare.py` for the paired measurements. The emulator results are in last_verification.txt and protection38.txt.

**ROM SHA-256**

`f3dcafc940591f999d291076adcb5d4702091c26af5b13506335182fc28d7279`
