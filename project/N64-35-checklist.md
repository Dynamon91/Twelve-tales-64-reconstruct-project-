# Twelve Tales · Nintendo 64 prototype 35

**The first recording now reaches its final image.** Build 35 continues from the windmill shore through the barn, the present, the illustrated book and the recorded restart. This segment spans frames 87,788–95,944, starting at 58:31.52 and ending at 1:03:57.80 exclusive. The preview lasts 5 minutes 26.28 seconds. Frame numbers start at zero.

The first video ends partway through a restart. This is a partial reconstruction of the material shown, with separate playable sections and timed replays. The recording does not establish a complete game, version number, level map or credit sequence. The second upload remains deferred.

## Controller 1

Hold the listed buttons during the opening or gallery and tap Start. Release the buttons once the scene appears.

| Entry | Play | Watch the timed replay |
| --- | --- | --- |
| Windmill hill | A + Start | B + Start |
| Hive | A + C-Up + Start | B + C-Up + Start |
| Inside the barn | A + C-Down + Start | B + C-Down + Start |
| Gift and book | Automatic playback | B + C-Right + Start |
| Previous lake, connected to the hill | C-Left + Start | C-Right + Start |
| Previous rafts | C-Down + Start | Use the lake replay |
| Earlier gift and pier | D-pad Left + Start | D-pad Right + Start |
| Earlier training | D-pad Up + Start | D-pad Down + Start |

C-Up + Start still enters the earlier pier. R + Start opens the returning intro. L + Start opens book selection.

### Playing from the hill

1. Walk with the stick or D-pad. Use A to jump and B to spin. Keep slightly right of center on the climb to pass the windmill. Follow the sign and approach the target until movement stops. Press Down to turn back. The target door stays shut.
2. Go around the hive and move forward across the bridge. Walk off the terrace into the water. Use Z to dive and A to rise. Hold Down to swim toward the sand. Release A and tap it again to jump onto the bank. Continue with Down until the scene changes.
3. Move Up toward the purple pad. Pass the bars on the left and return to the center for the blue door. The controls follow each area’s local axes.
4. Walk close to a crate and tap B. A spin from the air drives a downward hit. The prototype checks the crate on the left near the entrance, the middle-right crate and the two along the right wall. The four recorded breaks guided this rule. The original unlock condition is unknown.
5. Press Start to leave. Hold C-Down and tap B to restart live play. During automatic playback, B also returns to the gallery. The final image stays on screen until you leave.

## Provider checklist

### Completed in Build 35

- [x] Index the last 8,157 first-video frames. Keep the 25 Hz timeline through the final partial restart.
- [x] Connect the previous lake to the grass slope. Keep the target door and the barred passage closed. Use the blue door as the observed barn entry.
- [x] Implement the crop path, hive, bridge, second swim, spring pad, barn, crate contacts, splinters, pumpkin and gift. Add direct entry and live controls. Reuse earlier lake physics.
- [x] Reuse the shared desk sequence only after the Barn Busters page, then restore the recorded book and practice page. Preserve the final restart as a separate event.
- [x] Exclude the diagnostic digits, damaged image and static. Hold the clean partially turned page from frame 94,998 through 95,764. Use black through 95,803 and resume at 95,804. This preserves the elapsed time. The obscured images remain unknown.
- [x] Check 54 visual timing cues. Log possible sound repetitions from the first upload. The new route and the preview are silent to keep speech and recording noise out.
- [x] Export 32 unlabelled gameplay captures at native 320 × 180 and nearest-neighbor 960 × 540. Compare both sets with the emulator display memory.
- [x] Rebuild the 64 MiB big-endian NTSC cartridge in a separate directory and verify identical bytes. Check the host simulation, emulator inputs, bank contents and gallery return.

### Next on the first recording

- [ ] Correct the largest visual differences in the barn. Align the crates, rafters and door with multiple camera views. Recheck water color, platform height and the path at dusk.
- [ ] Improve the 3D meshes, lights, collision shapes and animation. Replace remaining flat elements where the video supplies sufficient evidence. Leave unseen surfaces unconfirmed.
- [ ] Increase the number of different pictures rendered per second and test occlusion and camera movement across transitions. Verify long continuous play from the opening on physical hardware.
- [ ] Isolate the music and game effects from the mixed recording. Verify each trigger and reject human voices, incidental sounds and controller noise. Recheck the older filtered intro and reward. No additional soundtrack was inserted.
- [ ] Verify the four crate conditions, flight paths and off-camera connections. Reconcile sections with earlier visits without inferring destinations from closed doors.

### Deferred second recording

- [ ] Compare shared landmarks and camera angles with the first recording. Record confidence before assigning extra rooms or changing level connections.
- [ ] Compare clean passages of music and effects to the first recording. Exclude speech and unrelated sounds. Add only verified material and recheck timing.

## Verification

| Measurement | Result for this segment |
| --- | --- |
| Source frames indexed and compared | 8,157 of 8,157 |
| Emulator display buffers matching the C renderer | 1,823 of 1,823 in order |
| Successive changes including the initial picture | 1,807, about 5.54 different pictures per second on average |
| Absolute timing difference from planned picture changes | 3.968 ms mean, 6.67 ms maximum at nominal 60 Hz |
| Lake to hill transition | 3 video refresh intervals after the last lake picture |
| Source matches in the central 278 × 180 pixels | 42, all black frames |
| Mean absolute channel difference across this segment | 48.624 out of 255 |
| Mean difference in gameplay through frame 93,983 | 59.442 out of 255 |
| Highest scene average | Barn and crates, 70.942 out of 255 |
| Largest single frame difference | Second swim, frame 90,884 |
| Additional checks | 1,120 camera views and 60,000 mixed controller inputs |
| Physical Nintendo 64 | Untested |

The timing figure compares the emulator with the chosen redraw schedule. The 25 fps preview repeats pictures between redraws. The gameplay uses textured geometry, jointed characters, sprites and background images. The book, reward and restart use sampled images. Exact source appearance, frame-by-frame movement and full 3D conversion remain incomplete. The 42 matching black frames do not establish matching gameplay.

**ROM** · Twelve-Tales-N64-35.z64 · NTSC · big-endian · 64 MiB

**SHA-256** · 2607a7aa58a30f3eca9774467bc357066c69bbc9a1dd8ad0ed8e430a5ea367fb
