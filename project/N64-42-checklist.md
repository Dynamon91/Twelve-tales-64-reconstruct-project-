# Twelve Tales · Nintendo 64 · Build 42

## Under the rafters

Hold C-Down and B, then tap Start to watch the barn replay. The revised sequence spans frames 93,366–93,557 of the first recording. Watch the tail extend as the character jumps under the beam, then change direction during the landing. The following crate climb returns to the Build 41 camera. Live controls and collisions are unchanged.

| Frames | Build 41 error | Build 42 error | Improved |
| --- | ---: | ---: | ---: |
| 93366–93557 | 69.424 | 64.855 | 107 |
| 93366–93437 | 68.971 | 57.819 | 55 |
| 93438–93473 | 59.835 | 67.063 | 2 |
| 93474–93497 | 84.297 | 78.07 | 17 |
| 93498–93557 | 69.772 | 66.687 | 33 |
| 93485–93485 | 114.444 | 75.698 | 1 |

The central 278 × 180 pixels were compared using mean absolute RGB channel error on a 0–255 scale. Lower is better. Across 192 source frames, 107 improved and 85 got worse. The same primary recording guided the pose estimates and evaluation. The reduction of 6.58% applies to this sequence only.

## Provider checklist

- [x] Measure 25 sets of landmarks at eight-frame intervals. Interpolate the foot position, silhouette height, tail angle, crate bounds, floor seam and beam clearance.
- [x] Build the profile tail from six rings of eight vertices. Allow the tail to move independently of the torso. Render the character behind the box during partial occlusion.
- [x] Project the post, crate and rafters. Sample wall and floor materials from frames 93,542 and 93,438. Keep the final texture bank below the entry framebuffer.
- [x] Compare all 8,157 ending frames. The revised sequence uses 53 submitted views. The close-up uses six updates in 24 ticks to keep the impact on time. Measurements outside the revised interval remained identical. The emulator matched 1,841 submitted buffers with maximum schedule deviation of 6.67 ms.
- [x] Check full framebuffer coverage on all 192 interpolated poses. Verify identical ROM builds, 1,120 live render checks and 60,000 mixed controller inputs.
- [ ] Refine the face, limb poses, floor perspective and landing. The shot uses separate projections for the character and the crate. The wall and floor still use sampled flat artwork. A continuous 3D room and exact camera path remain unresolved.
- [ ] Review the later climb and the crate impact. Keep screenshots private until the models and composition closely match the recording.
- [ ] Verify older audio for human speech and noise. The ending remains silent. Review the second recording after the primary footage. Test on a physical Nintendo 64.

## Reproduction

Follow the root README for the cartridge build. Run `python3 loft_compare.py` from project/ for the paired measurements. Compile loft_check.c with host GCC to test every interpolated pose. The camera and pose estimates are in rafter.h. The tail mesh is in profile_tail.h. See last_timing.csv for the individual display changes.

**ROM SHA-256**

`ddd72541900322a2a3b4b47235efe151eff38f9d36ed5051f826b4630be862a1`
