# Twelve Tales | Nintendo 64 prototype 30

This build covers frames 70,577–71,544 in the first recording, from the grass beyond the beach through the close-up logo after quitting. The 968-frame preview lasts 38.72 seconds. This is a playable reconstruction in progress. Original code, model coordinates and exact camera motion cannot be recovered from the recording alone.

## Try Lesson 3

Use controller port 1. Hold L + R + A, tap Z at the opening or in the gallery, then release all four buttons. From the previous pool, press L on dry grass above the sand. Both are review shortcuts. They make no claim about the original level boundaries.

Walk forward with the stick or D-pad, passing the stump on its right. Jump with A as you approach the post. Move to the grass to the right of the scarecrow and back toward the camera until the lesson appears. Stop there. Hold Z and tap C-Down to hit the target. Wait for it to come down before repeating. The yellow button direction is unclear in the recording, so this binding is provisional.

Start pauses or resumes. B in the book returns to the opening. In play, hold C-Down and tap B to reset the lesson.

## Provider checklist

- [x] Continued from the waterfall pool without adding an unconfirmed level name, reward or unlock.
- [x] Added the 31st playable section with perspective terrain, a 3D stump, gourds and a pumpkin scarecrow. The target rotates around a shared pivot and returns to the post after each hit. The player can miss.
- [x] Preserved the recorded lesson lettering, button symbol and in-game pause artwork. The 30 sampled page pictures advance on a separate clock while movement freezes. The book uses a fixed sepia picture from the recording.
- [x] Checked all 49 extra return-logo pictures in sequence against the ROM assets. The original boot picture follows after 118 nominal 60 Hz display intervals. The return sequence starts 10 ms early in the replay.
- [x] Verified the 228,220-byte texture bank and the earlier seven graphics banks against emulator memory. Verified 1,459 previous picture entries, all 1,010 earlier intro and reward images and audio blocks, the 30 book pictures and 49 return images against the packaged data.
- [x] Passed 12,400 render passes, 100,000 mixed movement ticks and coverage checks on 3,972 lesson, 10,380 pool and 2,547 stream views. Checked collision, attack range, repeat hits, pause and resume, reset, quit, previous opening, gallery navigation and 61 previous pool pictures.
- [x] Exported 16 screenshots at native size and 3× enlargement, verified against the raw display. The MP4 has one video stream and no audio. The new section is silent. The emulator recorded no audio buffer address changes during it.
- [x] Recreated the new texture and image banks from video one and matched them byte for byte. The executable uses 104,560 of 126,976 bytes. The two packed areas have 17,448 and 11,592 bytes free. Further footage will need more efficient storage.

## Timing and fidelity

Times start at frame 70,577. For each movement or prompt, the estimate uses the first changed display after the state change in the controller replay. The return logo uses direct image matching. Source cue selection has 40 ms granularity.

| Cue | Source time | Emulator time | Difference |
| --- | ---: | ---: | ---: |
| On the soil | 8.280 s | 8.350 s | 70 ms late |
| First jump | 11.840 s | 11.917 s | 77 ms late |
| Landing behind post | 12.640 s | 12.717 s | 77 ms late |
| Second jump | 13.960 s | 13.967 s | 7 ms late |
| Second landing | 14.720 s | 14.700 s | 20 ms early |
| Lesson 3 title | 15.760 s | 15.700 s | 60 ms early |
| Button instruction | 18.280 s | 18.283 s | 3 ms late |
| Challenge | 22.320 s | 22.367 s | 47 ms late |
| First attack | 23.520 s | 23.533 s | 13 ms late |
| Second attack | 27.920 s | 27.950 s | 30 ms late |
| Pause | 29.480 s | 29.483 s | 3 ms late |
| Returning logo | 36.760 s | 36.750 s | 10 ms early |

All 968 active pictures differ from the recording. Mean absolute RGB channel error was 42.178 out of 255 across the central 278 × 180 pixels. The largest error was at frame 70,850. At 25 fps the preview shows 421 successive picture changes counting the initial picture. The emulator repeats frames. No completion percentage can be inferred from these measurements.

## Next work

- [ ] Continue at frame 71,545. Compare the rest of the returning intro to the boot sequence, identify any divergence and trace all remaining cuts to the end of video one.
- [ ] Refine the camera turn around frame 70,850, field boundaries, lighting, texture edges, jump height and timing. Check the relationship of this field to earlier mill and barn views before joining maps.
- [ ] Replace Berri’s camera-facing poses, the bee, shoots and distant scenery with full 3D geometry and animation. Resolve visible clipping and occlusion. Improve text clarity and reproduce the dynamic pause photograph.
- [ ] After finishing video one, use the second upload to verify level placement and isolate background music, foley and character effects. Map triggers and remove human speech and recording noise. The older filtered intro and reward tracks still need a listening audit.
- [ ] Improve performance and test on physical Nintendo 64 hardware. The instrumented emulator used CIC 6102 after reporting an unrecognized boot loader. Hardware boot and timing remain unverified.
