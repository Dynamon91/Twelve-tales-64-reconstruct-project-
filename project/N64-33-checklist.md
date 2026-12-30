# Twelve Tales | Nintendo 64 prototype 33

**The first recording now continues from the blue present through the first underwater pursuit.** This section spans frames 77,308–80,633 inclusive. Frame numbers start at zero. The segment begins at 51:32.32 and runs for 2:13.04, ending immediately before the cut at 53:45.36.

Build 33 is an incremental reconstruction from one supplied recording. The desk and page still use footage-derived images. The playable field, walkway and underwater section combine projected geometry with sampled textures and flat effects. Full 3D conversion, exact pacing and a complete 1.1 recreation remain open.

## Play on controller 1

During the opening or gallery, hold the indicated button and tap Start. Release both.

| Shortcut | Entry point |
| --- | --- |
| D-pad Left + Start | Gift sequence followed by live play |
| D-pad Right + Start | Timed replay of the new section |
| C-Up + Start | Live shortcut near the stone pier |
| D-pad Up + Start | Previous training section with live continuation |
| D-pad Down + Start | Timed training replay followed by the new section |
| R + Start | Returning intro and book |
| L + Start | Book selection. Choose Conker with Left then A |

1. Wait for the glove to reveal the colored picture. After the birds rise, go forward a short distance and stop beside the scarecrow. Stay nearby until the two speech bubbles finish.
2. Follow the planted rows across the meadow and onto the pier. Use the stick or D-pad to move. Up follows the field axis toward the water even during a camera turn. Use A to jump and B to spin. Move around the tree if blocked.
3. Approach the second gift. The fish crosses in front of it and takes it. After the fish speaks, walk off either side of the pier. The recording goes right.
4. Hold Z to dive. Use the stick or D-pad to swim and hold A to rise. After the second taunt, rise near the surface in open water to reach the final hold. Stay clear of the underside of the deck while ascending.
5. Press Start to leave. B also leaves a timed replay or the final hold. During the playable portion, hold C-Down and tap B to restart from the selected entry point.

Live play waits for the required actions. The timed mode follows estimated positions and movement cues at the original 25 Hz timeline. These controls are prototype bindings. Both the pier and fish are local to this scene. The footage does not establish every world connection or the exact movement parameters.

## Provider checklist

### Done in this build

- [x] Continue from the training route without requiring a second shortcut.
- [x] Confirm all 1,006 training pictures, the next 24 gift pictures and the 803 earlier opening and hill pictures in the emulator. Verify live reset, exit and restoration of the previous field assets.
- [x] Align the desk scene with the earlier reward animation in the first recording. Use the matching practice page for the return from the rainbow. Keep “Way Of The Furry Fist”, “Swim Hungry Fishy” and “Hop To It” in the recorded order.
- [x] Add the glove reveal, island view, flock, scarecrow conversation, tracks in soil, planted rows, butterflies, waterfall and stone walk.
- [x] Separate the training reward from the next present. Play the fish crossing and both dialogue cues before returning control.
- [x] Add water entry, dive and ascent, pier supports and coral collision, an animated swimmer, the fish pursuit, bubbles and the two underwater taunts. Stop before any unverified catch or award.
- [x] Exercise all 3,326 scheduled simulation ticks with host coverage checks. Test both sides of the pier, reset, waiting, jumps, dive limits and 20,000 mixed input ticks with 426 additional camera checks.
- [x] Verify the emulator’s display sequence against the independent host build of the renderer. Compare every preview interval with the first recording. Export 32 native screenshots and 32 three-times enlargements. Check each against the displayed pixels.
- [x] Leave this section and the preview silent. The desk replay reads only the visual records. Prepare 24 visual markers for later sound review. Leave the second upload untouched.

### Still to do

- [ ] Continue at **frame 80,634**, where the camera changes at the waterline. Review the later swimming, raft, barn and book shots in recording order. No capture, gift recovery or level exit is implied at this stopping point.
- [ ] Correct the largest camera mismatch near 78,816. Refine the orbit, fish shape, swimmer poses, lighting, texture seams, waterline, clipping and occlusion. Rebuild the remaining sampled scenes, scenery, animals and effects in full 3D.
- [ ] Increase the number of unique rendered views. The 25 fps preview repeats pictures between display changes. Verify the input and camera behavior on a physical Nintendo 64. The instrumented emulator used its CIC 6102 fallback.
- [ ] Recover cartridge space before the next addition. Only 8,560 main-bank bytes and 6,592 lower-bank bytes remain. Preserve existing image and audio checks while repacking.
- [ ] Review the remaining 15,311 frames of recording one. Omit the diagnostic numbers at 95,049–95,765 and the static at 95,802–95,803. Preserve the restart at 95,804–95,944 as separate from gameplay.
- [ ] After the first recording, compare the second for landmarks, previously unseen content, music and effects. Review sound against the listed visual markers. Remove human voices and recording noise. The older filtered opening and reward audio still need a full listening check.

## What was measured

| Test | Result |
| --- | --- |
| Source frames and preview duration | 3,326 frames, 133.04 seconds |
| Submitted pictures matching the host renderer | 939 of 939 |
| Distinct successive displays including the initial picture | 896, about 6.7 per second |
| Absolute timing difference from the chosen replay schedule | 4.055 ms mean, 6.67 ms maximum at nominal 60 Hz |
| Exact active-picture matches against the uploaded recording | 0 of 3,326 |
| Mean absolute channel difference | 43.015 out of 255 across the central 278 × 180 pixels |
| Dynamic scene differences by region | 54.563 in the field, 52.507 on the pier, 55.378 in the water |

The timing measurement compares scheduled picture changes with actual emulator display updates. It does not measure pose accuracy. Source comparisons use the same crop in both pictures after scaling the reference to 320 × 180. The recording remains visibly different from the game, particularly during the camera turns and the underwater chase.

**Cartridge** · Twelve-Tales-N64-33.z64 · NTSC · 64 MiB · big-endian

**SHA-256** · 8ceb2cff7dc64f9085fc00b0513bb185e923a22a670f23c53d6c498a1f6ba556
