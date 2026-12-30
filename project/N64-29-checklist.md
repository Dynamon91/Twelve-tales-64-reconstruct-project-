# Nintendo 64 | Build 29 provider checklist

## Play the waterfall pool

Use port 1. Hold L + R + B and tap Z during the opening or in the gallery, then release the buttons. From the previous stream, press L on dry grass at the waterfall end. Both routes are prototype review shortcuts. The footage does not establish a separate level boundary or a link to the earlier pool.

Move with the stick or D-pad. Wade in and turn back to see the raft and companion. Enter again, hold B to dive and release B to surface. Stay near the center to pass between the bridge piers. Continue through the fish to the sandy slope. A jumps from land or the water surface outside the bridge. Hold C-Down and tap B to reset. Start exits.

## Done in this build

- [x] Indexed and compared all 1,196 frames from 69,381 through 70,576 in the first recording. This covers 47.84 seconds. The second recording remains deferred.
- [x] Added the 30th playable section to the prototype. The grass bank, descending bed, submerged bridge supports, blue columns and beach use textured 3D surfaces. Movement includes depth control, solid piers, collision with the columns, a return to the near bank and three jumps in the shallows.
- [x] Added source-derived swimming and jumping poses, animated water, spray, translucent bubbles, the companion, raft and moving fish. The bridge view includes the left grass bank visible when Berri surfaces.
- [x] Verified the packed field and six additional graphics banks in emulator memory. The program occupies 93,088 of 126,976 bytes. The lower bank has 65,368 bytes free. The main packed region has 577,704 bytes free.
- [x] Ran 12,000 render checks and 100,000 mixed movement ticks. The coverage tests found no unwritten pixels in 10,380 pool views and 2,547 previous stream views. Host tests used address and undefined behavior sanitizers.
- [x] Verified 1,459 picture entries, 1,010 decoded intro and reward images, 1,010 existing PCM blocks, opening playback, gallery navigation, restart and 61 previous pool frames.
- [x] Compared 16 native screenshots with raw emulator displays and verified the enlarged copies. The silent preview contains 1,196 frames at 25 fps without emulator overlays. No audio buffer address changes were observed during this section.

## Timing and visual checks

The reference begins at frame 69,381. Replay times use the next changed emulator display after each simulation event at nominal 60 Hz. The largest estimated difference among these 11 selected events is 50 ms.

| Event | Recording | Replay | Difference |
| --- | ---: | ---: | ---: |
| First splash | 0.640 s | 0.667 s | 27 ms late |
| Back on near bank | 2.800 s | 2.800 s | 0 ms |
| Second splash | 10.360 s | 10.383 s | 23 ms late |
| First submerged view | 12.200 s | 12.200 s | 0 ms |
| Surface by bridge | 16.800 s | 16.850 s | 50 ms late |
| Second submerged view | 19.800 s | 19.817 s | 17 ms late |
| Surface near sand | 39.280 s | 39.317 s | 37 ms late |
| First jump | 43.120 s | 43.117 s | 3 ms early |
| Second jump | 44.200 s | 44.217 s | 17 ms late |
| Leap toward grass | 45.520 s | 45.567 s | 47 ms late |
| Land on grass | 46.480 s | 46.467 s | 13 ms early |

No active picture matched the source exactly. The mean absolute channel difference was 60.581 on a 0–255 scale across the central 278 × 180 pixels. Frame 69,878 had the largest difference. The 25 fps export contains 659 successive picture changes counting the initial picture. The section still has visible repeated frames. See basin_comparison.csv, basin_events.csv and basin_frames.csv in the source archive.

## Remaining

- [ ] Continue the first recording at frame 70,577. Check the turn toward the windmill, barn and pumpkin patch before locating the next lesson. Verify the rest of the recording through the outro.
- [ ] Revisit the underwater transition near frame 69,878. Refine the bridge perspective, distant scenery, waterline, seafloor colors, lighting, texture seams, jump trajectories and camera turns. Verify geometry against other angles.
- [ ] Replace the camera-facing actors, fish, vegetation and distant images with fully modeled and animated 3D assets. Resolve collision and occlusion around the side banks. The passage remains an approximation.
- [ ] After finishing video one, use video two to check the location evidence and isolate music, foley and character sounds. Verify each trigger. Remove human voices and recording noise throughout. The earlier filtered intro and reward audio is unchanged and still needs a listening audit.
- [ ] Improve the display update rate and test on a physical Nintendo 64. The instrumented emulator reported an unrecognized boot loader and selected CIC 6102. Hardware compatibility remains unverified.
