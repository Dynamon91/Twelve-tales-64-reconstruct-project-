# Twelve Tales | Nintendo 64 prototype 31

This build continues the first recording from frame 71,545 through 73,175 inclusive. The preview runs 65.24 seconds. It starts at the returning logo and ends immediately before the cut to a distant view of the path. This build is a partial reconstruction. The version number 31 identifies this project build.

## Play the new sequence

Use controller port 1. Hold R and tap Start at the opening or in the gallery, then release both. At the open book press A for Conker. The recorded route waits for this input. The preview confirms immediately. Hold L and tap Start to jump directly to the book.

D-pad Right selects Berri and Left returns to Conker. A or Start confirms. B cancels to the gallery. The right branch reuses the earlier Berri arrival. That connection is a review option. The returning footage shows Conker selected.

At the end of the windmill conversation the last hill view holds. Press Start or B to return to the gallery. To enter from the previous section, hold L + R + A and tap Z, release, then pause Lesson 3 with Start and press B in its book.

## Provider checklist

- [x] Compared all 500 returning opening frames with the boot sequence. Used 482 matches and 18 replacement pictures from the return, all from video one.
- [x] Added 168 sampled images covering the end of the title chase, the candle, the book choice, the page flash and the flyover from the stone bridge.
- [x] Added the hill slope, sign, tapered tower and four moving sails in 3D. Timed the six frontal poses, side view, flying guide and five recorded speech bubbles.
- [x] Verified the Lesson 3 quit path and its 49 pictures, the next logo, both menu choices, cancel and all 160 earlier Berri arrival pictures.
- [x] Verified all 803 framebuffer switches in the new replay against the image banks and host renderer, including 135 rendered hill views. All 508 hill source times passed the host coverage test.
- [x] Verified 33 compressed banks against the build manifest, the 1,459 earlier indexed pictures, 1,010 earlier boot and reward images, 30 pause pictures and 49 restart pictures. The original boot, gallery, earlier pool, field banks and movement checks passed.
- [x] Exported 16 screenshots at 320 × 180 and 960 × 540 and checked their pixels against the emulator display. The preview contains one video stream, no audio, no capture UI and no added titles.
- [x] Kept the new segment silent. The emulator recorded its last audio buffer change at startup interval 24, before this replay began at interval 40. The earlier filtered opening and reward audio remains in the ROM and still needs a listening audit.
- [x] Scanned the 22,769 remaining frames of recording one for abrupt changes. Reviewed 91 candidates in before-and-after pairs. The source archive includes 35 individual notes and 56 swimming changes grouped for further review. This scan does not establish every edit or a new level.

## What the timing test measures

The controller replay uses nominal 60 Hz display intervals against 25 fps footage. Times are relative to the returning logo. The maximum difference between a scheduled picture change and its observed display was 6.67 ms. The times assigned to the poses, speech changes and camera movement are visual estimates. Any delay at the book adds to playback time.

| Selected event | Source frame | Source time | Emulator time |
| --- | ---: | ---: | ---: |
| Chase sample | 72,119 | 22.960 s | 22.967 s |
| Candle | 72,161 | 24.640 s | 24.633 s |
| Book choice | 72,340 | 31.800 s | 31.800 s |
| Stone bridge | 72,501 | 38.240 s | 38.233 s |
| Hill renderer starts | 72,668 | 44.920 s | 44.917 s |
| Mill cut | 72,829 | 51.360 s | 51.367 s |
| Greeting | 72,874 | 53.160 s | 53.167 s |
| Scarecrow line | 73,023 | 59.120 s | 59.117 s |
| Guide departs | 73,139 | 63.760 s | 63.767 s |
| Last frame starts | 73,175 | 65.200 s | 65.200 s |

There were 719 successive distinct pictures across 1,631 preview frames. All 1,631 differed from the recording. Mean absolute RGB channel error was 25.387 out of 255 across the central 278 × 180 pixels. The largest error occurred at frame 72,848. The sampled title, camera path, poses, edges of cutouts, billboard flowers, lighting, texture scaling, sign orientation and distance to the tower all need refinement.

## Next work

- [ ] Continue at frame 73,176 with the wide path view and follow the guide toward the scarecrow. Check frames 73,489, 73,524, 73,566 and 73,621 for dialogue cuts. Keep the route separate from the previous lesson until the spatial relationship is confirmed.
- [ ] Extend the path, gift, swimming, raft, barn and later book sequences. The book at frames 94,810 and 94,925 names Windmill Glade, Barn Busters, Way Of The Furry Fist, Swim Hungry Fishy and Hop To It. These labels support menu text. The exact entrances and connections still need evidence.
- [ ] Exclude the numerical readout and partial dropout at 95,049–95,765 and the static at 95,802–95,803. Preserve time across the gap. A logo restarts at 95,804 and the recording ends on a wrapped present at 95,944. There is no confirmed final credits sequence in these frames.
- [ ] Replace the sampled camera pass and camera-facing characters with full geometry and animation. Improve hill contours, parallax, occlusion, text and blade motion, especially around 72,848.
- [ ] After finishing video one, use the second upload to check geography and isolate music, foley and character effects. Remove speech and external noise before mapping any cues into the ROM.
- [ ] Recover more cartridge space before the longer sequences. The executable occupies 113,904 of 126,976 bytes. The two packed areas have 70,616 and 11,592 bytes free. The instrumented emulator defaulted to CIC 6102 after reporting an unrecognized boot loader. Physical N64 boot, timing and audio are untested.
