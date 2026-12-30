# Build 36 technical notes

See the [current checklist](N64-36-checklist.md) and [build instructions](../README.md#build-and-verify). The following Build 35 measurements and older release notes are kept for reference.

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

## Build and verification

Run the following commands in the extracted directory on Linux. Use mips-linux-gnu-gcc-14 and matching objcopy, liblz4.so.1, Python 3 and NumPy. The bundled binary inputs suffice to rebuild the cartridge. The host tests also use GCC with sanitizers.

```sh
sh build.sh
python3 check_rom.py
python3 check_clips.py
sha256sum -c SHA256SUMS
sh test35.sh
```

## Implementation

- `boot.S`, `player.c` and `n64.ld` form a freestanding VR4300 program in assembly and C. The software renderer writes 16-bit RGBA5551 framebuffers. The source archive includes generated data, assembly, C, Python asset tools, timing logs, a boot binary and the associated license. The program and geometry are reimplementations from the recorded views. The original source code and assets outside the footage are unknown.
- `last_step.h` owns the camera track, movement, obstacles, crate contact, bounce physics, break flags and drawing schedule. Live motion and estimated replay poses share collision dimensions and animation state. A pose is calculated for each tick, with display updates spaced farther apart. The pose table uses separate local coordinate systems for eight sets. A cut does not establish a world coordinate or a level connection.
- `last.h` draws textured surfaces, the articulated player, hive, crate particles and the two visible faces of the rotating present. It also uses sprites and sampled backgrounds. The camera, contact shapes, lighting, texture filtering, occlusion and rotation are estimates. The circular target's lower center is hidden by the player. A reflected piece of the upper arc covers that part of its texture.
- `last_assets.py` extracts and masks 51 samples from the first upload. The 436,688-byte material bank compresses to 189,400 bytes. Its base address is 0x8030d800. The bank shares space with earlier actor and lake data. `last_play.h` and `shoal_play.h` restore these on exit. The first timed view is rendered in advance at 0x80380000. The picture handoff uses the previous clock.
- `last_pages.py` generates 125 indexed 192 × 108 images for the gift, book and restart. These use 64 colors per image in a 256-entry palette and 980,744 compressed bytes. A further 164 selections reference the preexisting reward pictures using `ending_alignment.csv`. The white picture at frame 94,367 is held from 94,365, leaving time to load the next page. Only the image part of the shared reward is drawn here. The original book and gift sequences remain flat.
- `layout.py` packs data into the lower and main banks. The program occupies 208,192 of 258,048 bytes. The unpacking area in RAM begins at 0x80040000 and the jump bank at 0x8020d000. The checked build leaves 53,376 bytes free in the lower bank and 208,448 in the main bank.
- `SHA256SUMS` covers 45 files including the ROM, compiled program and loaded input banks. The first upload SHA-256 is `75b401ff645fe17a7f91193f539456298e0a35fe759a1dcb6223c664d334acd3`. Both videos remain external. The generated inputs suffice to compile without them.

### Recreate this segment’s data

To regenerate the final material bank and page records from the supplied first video, set the shell variable `FIRST` to its path. Use FFmpeg, Pillow and NumPy. The optional temporary raw file shares a single decoder pass between the two extractors. Use a fresh cache for every video. Versions of the scaler, quantizer and compressor can affect the result.

```sh
cache=$(mktemp -d)
python3 last_assets.py "$FIRST" "$cache/ending.rgb"
python3 last_pages.py "$FIRST" "$cache/ending.rgb"
sh build.sh
```

## Emulator verification and capture

Use an isolated little-endian Linux environment. The emulator and compiler binaries are external. The test uses Mupen64Plus core eb403312affbf1e17ad3338367e9a998b2dc90a0 at /tmp/mupen64plus-core-master. Apply emulator.patch using patch -p1 at the root of the clean core, then run make all VULKAN=0 OSD=0 DEBUGGER=1 NO_ASM=1 in projects/unix. The patch forwards each video interrupt to the capture tool and reads a deterministic sequence of controller words. The capture scripts reuse fixed files in /tmp. Run them sequentially.

Run `bash replay35.sh "$FIRST"` to replay the hill through the end, verify display buffers, regenerate the first-video mapping and comparisons, and export the preview and both sizes of PNG. Omitting the argument uses the precomputed source mapping for this emulator. Use FFmpeg with libx264 and at least 3 GiB of temporary storage. The emulator test reads display memory directly without a video or audio plug-in. It reported an unknown CIC and used its 6102 fallback.

Run `bash live35.sh` for direct hill and barn controls, restart, gallery exit and the lake connection. Run `bash hold35.sh` to test leaving the automatic ending during the protected hold. The previous regression scripts are `live34.sh`, `live33.sh`, `live32.sh`, `story_paths.sh` and `regress32.sh`. Use Bash and run them one at a time. Earlier checklists and historical test outputs retain the measurements for their own builds.

### Audio and timing evidence

`python3 last_sound.py "$FIRST"` uses SciPy and FFmpeg to compare short excerpts of the supplied mix at 16 kHz. Five templates come from the earlier swim, and nine from the current segment. A normalized correlation peak of at least 0.32 makes a review candidate. The file records 159 candidates plus nine self matches. The clip near the first crate has a 0.7554 match near the fourth crate at 3,757.04544 seconds, 245.44 ms after the visual marker. Another excerpt taken at water entry repeats 100 times, even during the page turn. This is reason to check for repeated background music or noise before assigning a splash. The scores alone cannot identify sounds or establish voice removal. No extracted audio from this section plays in the new scenes.

| Evidence | Contents |
| --- | --- |
| `lesson_evidence.csv`, `geometry_references.csv`, `ending_observations.csv` | Visible landmarks, assumptions and unresolved geography |
| `last_samples.csv`, `last_pages.csv` | Texture rectangles and page image provenance |
| `last_motion.csv`, `last_schedule.csv` | State at each source frame and the subset submitted for display |
| `last_timing.csv`, `last_events.csv` | Display hashes, video interrupts and 54 visual cue times |
| `last_frames.csv`, `last_comparison.csv`, `last_report.csv` | Source and display hashes, measured image differences and scene averages |
| `last_audio_review.csv`, `last_sound_matches.csv` | Visual review markers and waveform search results |
| `live35.txt`, `host35.txt`, `protection35.txt`, `shots35.txt` | Controller, simulation, protected hold and screenshot checks |
| `index.csv` | Screenshot filenames, nominal video interrupt and corresponding source frame |

## Earlier releases

The following notes describe historical files, commands and remaining work at the time of each build. Use the Build 35 instructions at the top for this archive.

# Twelve Tales | Nintendo 64 field prototype 29

This 64 MiB big-endian Z64 targets NTSC. The original source footage is a visual and timing reference. The program, map coordinates, motion and camera are estimates. Earlier prototype controls and test records appear in the history below.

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

## Build and verification

Run the following commands in the extracted directory on Linux. Use mips-linux-gnu-gcc-14 and matching objcopy, liblz4.so.1, Python 3 and NumPy. The bundled binary inputs suffice to rebuild the cartridge. The host tests also use GCC with sanitizers.

```sh
sh build.sh
python3 check_rom.py
python3 check_clips.py
sha256sum -c SHA256SUMS
sh test29.sh
```

The ROM starts at boot.S and player.c. field.h dispatches the simulation, bank changes and drawing. basin.h contains the playable pool and its local coordinates. brook_mesh.h supplies the fixed-point projector and scanline quadrilateral renderer. The floor uses perspective along each row, and the camera changes height and pitch underwater. The constrained forward view simplifies the turns. Textures use RGBA5551. The first recording supplies all sampled artwork. Run python3 basin.py with the first MP4 path as its argument to regenerate basin.bin and basin_assets.h using FFmpeg, Pillow and NumPy. Different scaler versions may change the result. Earlier poses and matching fish samples from the same recording are reused.

The pool is world index 29. A value of 10 in the existing transition field requests the new graphics bank. It expands into physical RDRAM at 0x90000. brook_sequence.inc preserves the build 28 controller inputs. input_sequence.inc drives this build. basin_review.c is a host inspection harness. Only the emulator captures appear in the screenshot set.

## Replay and evidence

Use an isolated little-endian Linux environment. The emulator and compiler binaries are external. The test uses Mupen64Plus core eb403312affbf1e17ad3338367e9a998b2dc90a0 at /tmp/mupen64plus-core-master. Apply emulator.patch using patch -p1 at the root of the clean core, then run make all VULKAN=0 OSD=0 DEBUGGER=1 NO_ASM=1 in projects/unix. The patch forwards each video interrupt to the capture tool and reads a deterministic sequence of controller words. The capture scripts reuse fixed files in /tmp. Run them sequentially.

Run bash replay29.sh with the original first recording as its optional argument. With that file, the script regenerates the source map and error measurements. Otherwise the supplied frame index selects the display intervals. This produces the preview and screenshots before the previous pool regression overwrites the display dump. bash regress29.sh checks the decoded graphics banks, opening, gallery, restart and previous pool.

The active picture is 320 × 180. The MP4 uses nearest-neighbor enlargement to 960 × 540 and H.264 compression. The raw display data is the reference for the PNG checks. To verify the images independently, run bash verify_screens29.sh /tmp/cap /tmp/vi.bin after screens.sh and before a subsequent emulator invocation. display_hash.txt identifies the entire 3,001-record display dump. The dump is external to this archive.

basin_log.h samples emulator memory and is excluded from the ROM. The columns of basin_timing.csv are VI number, x, z, jump height, cyclic tick, depth, swimming flag, entry count capped at three and remaining spray ticks. basin_frames.csv maps each source frame to a nominal display interval and records separate hashes of the 640 × 360 source RGB buffer and emulator display words. The simulation state can lead the displayed picture. basin_events.csv compares selected events to the first changed display after each trigger. The frame comparison scales the reference to 320 × 180 with Lanczos, expands emulator color channels to 8 bits and discards 26 columns on each side of both pictures to exclude source borders. It measures the remaining images directly without aligning or warping them. Counts and errors describe one emulator run.

## History

All older build notes below refer to their respective releases. Use the Build 29 instructions above for the current replay.

# Nintendo 64 | Build 28 provider checklist

## Play the stream

From the opening or gallery hold L + R + C-Down and tap Z. From the previous channel cross the water to the grassy left bank and press L. Both entries are prototype review shortcuts. They make no claim about the original level boundary.

Wait to watch the companion, then head forward and left into the stream. Stay near the middle to pass between the stone piers and touch the first acorn. Continue beneath the wooden bridge, then exit left onto grass toward the waterfall. Use the stick or D-pad to move, A to jump and Z + C-Down to stomp. Hold C-Down and tap B to reset. Start exits.

## Done

- [x] Used only video one. Indexed frames 68444–69380 inclusive at 25 fps. Reviewed the wall, water entry, separate stone and wooden crossings, bend and waterfall approach.
- [x] Added playable area 29 with textured 3D surfaces for the channel, banks, wall, piers, vault and wooden deck. Implemented collision, moving water, splashes, a following companion and contact flash. No level unlock or permanent reward is inferred.
- [x] Repacked the field and five more graphics banks. Verified their decoded contents in emulator RDRAM. The program occupies 81024 of 126976 bytes. Remaining graphics capacity is 184448 bytes below the first MiB and 577704 bytes in the main packed region.
- [x] Passed 11600 render checks, 100000 mixed movement ticks and a separate 2547-view coverage sweep with address and undefined behavior sanitizers. Verified 1459 indexed pictures, 1010 decoded opening and reward images, 1010 existing PCM blocks, opening playback, gallery navigation and 61 pool frames.
- [x] Verified 16 native screenshots against raw display buffers. The preview contains 2247 display intervals at nominal 60 Hz with 292 changed game displays over 37.45 seconds. Both the new section and the preview are silent.

## Timing checks

The reference start is frame 68444. Replay times use the next changed display after the corresponding simulated action. These are selected visual landmarks. They do not measure pixel fidelity or certify timing between landmarks.

| Cue | Source time | Replay time | Difference |
| --- | ---: | ---: | ---: |
| Water entry spray | 13.600 s | 13.650 s | 50 ms late |
| Acorn sparkle | 21.200 s | 21.183 s | 17 ms early |
| Passing under the wood deck | 27.840 s | 27.800 s | 40 ms early |
| Exiting on the left bank | 34.240 s | 34.067 s | 173 ms early |

## Remaining

- [ ] Continue at frame 69381. Check the pool, waterfall and blue figures before assigning a path to any previous area. Finish the first recording through the outro before using the second.
- [ ] Replace the masked actors and distant scenery with models, rigged animation, lighting and continuous camera motion. Refine cutout edges, texture repetition, surface seams, movement speed, collision limits and handoffs between areas.
- [ ] Measure and improve the low display update rate. Check frame timing and cartridge compatibility on physical Nintendo 64 hardware. Current tests use an instrumented emulator.
- [ ] Map environmental and character sounds to events. Audit all existing audio for residual speech and noise. The prior approved intro and reward PCM data are unchanged. No new audio was added.

## Reproduction for build 28

Build with sh build.sh on Linux using Debian mips-linux-gnu-gcc-14 and matching objcopy, Python 3, NumPy and liblz4.so.1. Raw inputs are included. Run python3 check_clips.py and python3 check_rom.py after building, then sha256sum -c SHA256SUMS. The host tests use sh test28.sh with GCC and sanitizers. Rebuilding the texture bank alone uses python3 brook.py with the first video path as the argument, Pillow and FFmpeg. Use the included texture bank for byte comparisons.

brook_mesh.h implements the fixed-point scanline renderer. brook.h defines geometry, motion, approximate coordinates, gameplay and drawing. The renderer projects short 3D strips in depth order with affine UV interpolation and a forward-facing camera. Actors and background images remain flat. The arch and wood deck can be traversed underneath. Walking over their tops has not been established. The initial companion movement, bounds and controls are estimates. brook_review.c is a host inspection harness with fixed positions. Its images are separate from the delivered screenshots, which were captured on the emulator.

Use the emulator setup described below with emulator.patch applied to a clean core. Run bash replay28.sh in a disposable environment. It uses fixed temporary files and reuses the display dump for the pool check. To regenerate the timing map, run python3 brook_map.py with the first recording path and /tmp/vi.bin as arguments after the first emulator invocation and before the pool replay. Run bash regress28.sh for bank, opening, gallery and pool tests. brook_log.h reads the simulated world from emulator memory for diagnostics only. It is not compiled into the cartridge. The host capture assumes a little-endian Linux system.

The first input sequence is now the stream review. canal_sequence.inc preserves build 27 inputs. brook_timing.csv contains the display interval, x, z, height, cyclic tick, idle animation time, hit, flash and spray counters without a header. brook_frames.csv assigns each source frame to its nearest nominal display interval. Its hashes separately identify source RGB bytes and raw little-endian emulator words. They are different representations and the map is not an image match test. State samples can precede their displayed result. brook_events.csv reports four approximated comparisons using the first changed display after a state trigger. Input and camera motion are estimated. Replay performance varies by emulator and hardware.

## Historical implementation notes

Earlier checklists and controls below refer to their respective builds. For current controls and remaining work use the Build 29 section above.
# Nintendo 64 | Build 27 provider checklist

## Play the water channel

At the opening or gallery hold L + R + C-Left and tap Z. From the companion practice area press L after a successful paired stomp. These are review shortcuts. The recording does not establish a level transition here.

Use the stick or D-pad to move. Approach on the orange side, jump left with A and walk upstream to the acorn. Z + C-Down performs a paired stomp. Continue left onto grass. Hold C-Down and tap B to reset. Start exits. Controls and distances are provisional.

## Done

- [x] Reviewed selected frames from 67152 through 68444 of the first recording. Logged the water, sign, grille, frogs, acorn and opposite bank in two evidence tables. Kept the second recording deferred.
- [x] Added playable area 28 with projected terrain, moving water, masked sprites, companion movement, wading, splash effects and a closed grille. Acorn contact briefly flashes and hides the sprite until reset. This interpretation awards nothing.
- [x] Checked the review shortcut, jump, contact, closed boundary, stomp, grassy bank and reset. Completed 11200 render passes and 100000 mixed movement ticks under sanitizers. Corrected the channel stomp height after observing clipping.
- [x] Verified 1459 indexed pictures, 1010 decoded opening and reward images, 1010 existing PCM blocks and four compressed graphics banks. Program uses 71040 of 71680 bytes. Packed space remaining is 334760 bytes.
- [x] Replayed 500 opening pictures and sound buffers, 50 gallery pictures, reverse, restart and 61 pool frames in an instrumented emulator. Verified 16 native screenshots against display buffers. The 19-second preview and new area are silent.

## Remaining

- [ ] Track the camera along the striped wall from frame 68444. Check the companion return, acorn behavior and frog interactions before assigning any route, trigger or reward.
- [ ] Recover model geometry, camera motion, rigged characters, lighting and physics. Resolve repeated textures, cutout edges and sprite overlap. Review every frame and transition through the outro. The interactive replay uses test inputs and its own timing.
- [ ] Finish video one before comparing additional locations and sounds with video two. Verify event timing and audit all existing audio for residual speech and noise before release. No new voices or music were introduced.
- [ ] Recover program space before further expansion and verify on physical Nintendo 64 hardware.

Historical checklists and reproduction instructions are in README.md.

Run python3 canal.py with the first recording path as its argument to regenerate canal.bin and canal_assets.h. Normal builds use the included bank. The review inputs are in input_sequence.inc. The previous inputs are saved in duo_sequence.inc.

# Nintendo 64 | Build 26 provider checklist

## Play the companion sequence

At the opening or gallery hold L, R and C-Right and tap Z. Alternatively press L after two successful pumpkin stomps in the previous practice area. Both shortcuts are for review. The two-hit threshold is an estimate.

Stay at the starting position. Hold Z and tap B to call the companion. Wait until it stands on the left near the winged creature. Hold Z and tap C-Down for a paired stomp. Walk to see the companion follow. A jumps. Hold C-Down and tap B to reset. Start exits. These mappings reuse earlier prototype controls. The footage does not establish the exact inputs.

## Done

- [x] Used only the first recording. Logged selected evidence through frame 67140. Added a 27th playable area with a hollow tree face, moving soil, burrowing pumpkin, purple companion and winged creature.
- [x] Added a call, coordinated jump and impact, reaction and follow movement. The response is triggered by companion proximity. The exact trigger, dialogue speaker and pumpkin path are uncertain. No gift or lesson completion is inferred.
- [x] Tested solo and paired stomps, following, reset, 10800 render passes and 100000 mixed movement ticks under sanitizers. Verified 1459 indexed pictures, 1010 full opening and reward images, 1010 existing audio blocks and five relocated playback tables.
- [x] Compressed three graphics banks from 474144 to 184016 bytes and checked exact decompression. Program uses 68192 of 71680 bytes. Packed space remaining is 393688 bytes.
- [x] Replayed the shoreline, stomp lesson, 61 pool pictures, 500 opening pictures and sound buffers, 50 gallery pictures, reverse and restart in an instrumented emulator. Captured 16 screenshots and an 18-second silent preview. No new audio was added.

## Remaining

- [ ] Follow the orange field and channel around frame 67140. Verify camera orientation, companion behavior, reward conditions and links to previous areas.
- [ ] Replace projected ground, cropped characters and sampled sequences with continuous 3D geometry and animation. Resolve sprite edges, visual overlap, texture repetition, clipping at jump height, pacing and exact movement.
- [ ] Complete the first recording before using recording two to check placements and sound. Verify all audio triggers, voice removal and external noise removal. Test on a physical Nintendo 64.

Earlier checklists in README.md record historical results.
# Nintendo 64 | Build 25 provider checklist

## Play Lesson 2

At the opening or gallery hold L, R and C-Up, then tap Z. From the shoreline, press L on the grass between the beach and stream. These are review shortcuts. Walk straight forward to the scarecrow and wait for the three prompts. Move left to stand over the large pumpkin, hold Z and tap C-Down. Move right for the next target. A jumps. Hold C-Down and tap B to reset. Start exits.

The recording clearly shows Z and a yellow button. C-Down is a provisional interpretation of the small arrow. The prototype uses an automatic leap and downward strike. Distance, hit radius, prompts, timing and alternating targets are estimates.

## Done

- [x] Used only recording one. Logged selected evidence through frame 66050. Berri turns away from the water near the masonry. No entrance there was established.
- [x] Added a 26th playable area with the windmill approach, birds, scarecrow, three lesson prompts, pumpkin impacts and reset. The area uses cropped sprites and projected terrain. This is a practice loop with no inferred completion or reward.
- [x] Tested a missed stomp and two successful hits, reset, 10400 render passes and 100000 mixed movement ticks under sanitizers. Verified 1459 indexed pictures, 1010 full opening and reward images, 1010 existing audio blocks and the new asset bank.
- [x] Replayed the 61 pool samples, 500 opening pictures and audio buffers, 50 gallery pictures, reverse and restart. Captured 16 emulator screenshots and a silent 23-second preview. No audio added.
- [x] Program uses 66960 of 71680 bytes. Packed space remaining is 242536 bytes.

## Remaining

- [ ] Continue around frame 66050 by the wooden structure. Check the moving soil, pumpkin behavior, number of impacts, reward and next lesson. Verify the yellow button when a clearer view is available.
- [ ] Measure continuous travel from shore and check how this patch relates to earlier lessons. Replace cutouts, sampled sequences and projected backgrounds with full 3D models. Refine ground texture repetition, camera, contact effects, prompt edges and pacing.
- [ ] Finish recording one before reviewing recording two for location and audio evidence. Verify speech and noise removal throughout. Test on a physical Nintendo 64.

Earlier checklists in README.md record historical results.
# Nintendo 64 | Build 24 provider checklist

## Play the shoreline

From the opening or gallery hold L, R and D-pad Left, then tap Z. Alternatively, finish both fish taunts in the pool, release B to surface and press L while afloat. Both shortcuts are for review. The exact connection is still under study.

Hold Up and press A to leave the water. Go straight past the flowers and jump with A near the channel, keeping the lowest acorn centered. The pickup flashes and briefly displays the energy indicator. Hold C-down and tap B to reset. Start exits.

## Done

- [x] Used only the first recording. Logged selected evidence through frame 63340. Added a 25th playable area with an angled bank, flower patch, shallow channel, slope and a return path.
- [x] Placed three acorns. The bottom one disappears once per visit after a successful jump. Two remain visible. The exact change to energy is unknown. This pickup does not return the fish's present.
- [x] Moved the field data to ROM offset 0x12800. The program uses 63296 of 71680 bytes. Packed space remaining is 450504 bytes.
- [x] Tested shore access, jumping, pickup, repeat prevention and reset. Ran 10000 render passes and 100000 mixed movement ticks under sanitizers. Verified field and shore graphics, 1459 indexed pictures, 1010 full opening and reward images and 1010 existing audio blocks.
- [x] Replayed the 61 pool samples, 500 opening pictures and audio buffers, 50 gallery pictures, reverse and restart in an instrumented emulator. Captured 16 shoreline screenshots and a silent 13-second preview. No new audio was added.

## Remaining

- [ ] Follow the return to water near frame 63340. Check the masonry against earlier landmarks before linking it to any other area. Verify the upper acorns, energy value and missing present independently.
- [ ] Refine the estimated shore geometry, collision bounds, texture seams, jump timing and camera. Replace character and prop cutouts and sampled sequences with continuous 3D animation.
- [ ] Finish the first recording before using the second to confirm placements and isolate sound. Check every audio trigger, remove human voices and recording noise throughout, and test the ROM on physical hardware.

Earlier checklists in README.md record historical results.
# Nintendo 64 | Build 23 provider checklist

## Play the pursuit

Hold L, R and D-pad Right, then tap Z during the opening or gallery. Walk forward to the fish. After the dialogue, jump off the right side with A. Hold B and steer around the pool. Alternate directions to avoid swimming into a boundary. Release B to rise, then use A to jump back onto the stone path. Hold C-down and tap B to reset. Start exits.

## Done

- [x] Extended the existing waterfall area using only recording one. There are still 24 playable areas. Logged selected evidence through source frame 63135.
- [x] Added a perspective seabed, eight projected blue formations, five striped fish, two colored fish, a rear swimming pose and rising bubbles. The fish move along estimated paths.
- [x] Added two taunts. The first requires 96 local units of underwater travel after the present scene. The second requires 370 total units and at least 581 simulation ticks from the first trigger. These distances are estimates. Neither taunt awards the present.
- [x] Verified all 61 sampled pool pictures in order in the emulator. Source starts 62128 and 62612 at 25 fps are 19.36 seconds apart. Capture intervals 1156 and 2322 at nominal 60 Hz are 19.43 seconds apart.
- [x] Passed 9600 render checks, 100000 mixed movement ticks and dedicated pursuit tests. Verified 1459 indexed pictures, 1010 full opening and reward images and 1010 audio blocks. Replayed 500 opening pictures and audio buffers, 50 gallery pictures, reverse and restart.
- [x] Captured 16 screenshots and a silent 29-second pursuit preview. No new audio or voices were added. Program space remaining is 1312 bytes. Packed space remaining is 582664 bytes.

## Remaining

- [ ] Reconstruct the swim uphill, jumps onto the yellow bank and grassy flower patch around frames 62745–63060. Verify the vertical pickup trail separately from the missing present. The grassy bank is not connected yet.
- [ ] Check the route from the windmill. Replace cutouts, sampled dialogue scenes and mirrored textures with fully modeled geometry and continuous animation. Correct visible borders, depth ordering, camera and pacing.
- [ ] Finish recording one before cross-checking locations and audio with recording two. Verify all sound triggers, remove human voices and external noise throughout, and test on a physical Nintendo 64.

Earlier checklists in README.md record historical results.
# Nintendo 64 | Build 22 provider checklist

## Waterfall and swimming

From the opening or gallery hold L, R and D-pad Right, then tap Z. Alternatively press L near the windmill door on the previous bridge. Both are review shortcuts. Walk forward to trigger the fish encounter. Jump right with A. Hold B to swim below the surface and steer with the stick or D-pad. Release B to rise. Press A beside the path and steer back onto it. Hold C-down and tap B to reset. Start exits.

## Done

- [x] Used only the first recording. Logged selected evidence through frame 62164. Added the 24th playable area and a projected stone crossing with two rafts, a present, water entry, surface movement, three swimming fish and an exit jump.
- [x] Matched 37 sampled images in sequence in both emulator captures. The fish scene uses every fourth source frame from 60978 through 61122. The prompts come from 61216 and 61233.
- [x] Passed water movement assertions, 9600 render checks and 100000 mixed movement ticks under sanitizers. Verified 1435 indexed images, 1010 full opening and reward images and 1010 previously processed audio blocks. Replayed 500 opening pictures and sound buffers, 50 gallery pictures, reverse and restart.
- [x] Captured 16 screenshots and a 24-second silent emulator video. This area adds no sound or voices.
- [x] The program uses 58672 of 61440 bytes. Packed space remaining is 1038040 bytes.

## Remaining

- [ ] Trace the fish chase after the taunt near frame 62164 and verify whether the present returns. Check the grassy shoreline between the mill and pool before making a continuous route.
- [ ] Replace projected surfaces, mirrored water textures, cutouts and sampled footage with full 3D geometry and animation. Resolve visible seams, borders in recorded samples, prompt backgrounds and missing frames. Depth, speed, jumping and camera placement are estimates.
- [ ] Finish the first recording. Then use recording two to cross-check locations and extract sound. Audit the entire mix for human voices and recording noise. Map music, splashes, swimming and fish sounds to verified events.
- [ ] Check timings and controls on a physical Nintendo 64. Current tests use an instrumented emulator.

Earlier checklists in README.md record historical results. This build remains a prototype.
# Nintendo 64 | Build 21 provider checklist

## Windmill bridge

Hold L, R and D-pad Up and tap Z from the opening or gallery. R skips the sampled approach. From the playable rooftop, hold Down at the near edge and jump with A to start the same sequence. This edge trigger is an estimate based on Berri leaving the roof. On the bridge, move with the stick or D-pad and jump with A. B while holding C-down resets the bridge. Start exits.

## Done

- [x] Used only the first recording. Reviewed the roof jump, wall, hilltop sign, windmill, stone path and turn toward the waterfall. Selected landmarks and uncertainties are logged in lesson_evidence.csv and geometry_references.csv.
- [x] Added a 23rd playable area with an inclined crossing, rail limits, jumps, a closed doorway and returning movement. The bridge grade and bounds are estimates. Berri and the flowers are cutouts and the facade is projected.
- [x] Retained 114 sampled images from frames 59790 through 60581 at seven-frame intervals. The approach is sampled playback. Control returns at the bridge.
- [x] Repacked the rooftop sequence losslessly and moved the picture index out of the boot program. Packed free space grew from 348872 to 1978208 bytes including the new area. Program space remaining is 6592 bytes.
- [x] Decoded all 1398 indexed images and 1010 full opening and reward images. Verified 1010 previously processed audio blocks. Ran 9200 render passes and 100000 mixed movement ticks under sanitizers.
- [x] Matched 114 bridge approach samples and 290 rooftop samples in order in Mupen64Plus. Rechecked 500 opening pictures and audio buffers, 50 gallery pictures, reverse navigation and restart.
- [x] Captured 16 emulator screenshots and a 42-second silent preview. No new audio was imported.

## To do

- [ ] Continue from the mill turn near frame 60789. Measure the shoreline, path to the waterfall, fish dialogue and swimming controls. A sign label alone does not establish a playable connection. No mill interior was observed.
- [ ] Refine the bridge edges, water, camera motion, building geometry and character animation. Replace sampled transitions with continuous 3D traversal. Verify every frame and recording artifact.
- [ ] Revisit recovery, sign text, branch behavior, nightfall, companion actions and the exact roof release. Validate all audio triggers, voice removal and external noise removal.
- [ ] Finish the first recording before using recording two to corroborate extra areas and isolate music and effects. Verify positions before connecting levels.
- [ ] Test timing, controls and rendering on physical Nintendo 64 hardware.

## Build and verification

Run sh build.sh using Debian mips-linux-gnu-gcc-14 and binutils, Python 3, NumPy and liblz4.so.1. Run python3 check_clips.py and python3 check_rom.py after the build. duo.py recreates duo.bin and duo_assets.h from the first upload using FFmpeg and Pillow. No video is required for a normal build.

The emulator test used Mupen64Plus core eb403312affbf1e17ad3338367e9a998b2dc90a0 at /tmp/mupen64plus-core-master with emulator.patch applied using patch -p1 in that directory. Build from projects/unix with make all VULKAN=0 OSD=0 DEBUGGER=1 NO_ASM=1. Use a disposable Linux environment for bash replay28.sh, which writes temporary files under /tmp. The preview uses display intervals 50 through 2296 at 60 Hz. input_sequence.inc drives this test and ridge_sequence.inc drives the earlier roof regression. Earlier notes and test logs apply to their respective builds.

# Nintendo 64 | Build 20 provider checklist

## How to play

From the opening or gallery hold L, R and D-pad Down, then tap Z. Alternatively press L in Berri’s pumpkin field. These shortcuts open a review sequence. R skips the approach to the second attempt. Press A at the blue prompt or during the second swing to queue the launch. Without A the final swing repeats. Once on the roof, move toward the camera with Down, jump with A and touch the acorn. Hold C-down and tap B to reset the roof. Start exits.

## Done

- [x] Used only the first recording. Logged selected evidence through frame 59730 in lesson_evidence.csv.
- [x] Preserved the observed order of the field, water, blue door, first failed swing, second swing and roof. The sampled approach contains 290 images from frames 56816 through 59358. The first attempt is automatic. A gates the second launch. The exact release rule remains unknown.
- [x] Added a 22nd playable area with a perspective ridge and two sloping roof faces. Movement is confined to the crest. Jump, acorn pickup and reset are active. Character poses are still cutouts. Dimensions and pickup bounds are estimates.
- [x] Matched all 290 samples in order in Mupen64Plus. First sample at display interval 39 and playable roof at 6157. That is 101.97 seconds at 60 Hz versus 101.84 seconds for source frames 56816 to 59362.
- [x] Passed 8800 render passes and 100000 movement ticks under sanitizers. Verified 1284 indexed images, 1010 full opening and reward images, 1010 processed audio blocks, plus the 500-frame opening and gallery controls in the emulator.
- [x] Included 16 native screenshots and enlarged copies. The 115-second preview is silent. No audio from the new segment was added.

## To do

- [ ] Continue the first recording from frame 59730. Verify the roof exit, camera turns and nearby windmill. The blue door and the earlier tree have no confirmed link to another level. No clear companion attack was established.
- [ ] Recover space before extending the recorded sequences. This build has 348872 packed bytes and 1392 program bytes free.
- [ ] Finish continuous 3D traversal, character models, collision, swing physics, animation and texture checks. Verify the source timing frame by frame and check for recording artifacts.
- [ ] Resolve the earlier sign, recovery, branch behavior, nightfall and companion mechanics. Verify sound triggers and exclude all human voices and external noise.
- [ ] After finishing the first recording, check recording two for extra areas and isolated music and effects. Validate level locations before linking them.
- [ ] Test on physical Nintendo 64 hardware.

The preview covers VI samples 39 through 6938. input_sequence.inc drives this test. training_sequence.inc preserves the preceding test. ridge.py rebuilds ridge.bin from recording one. Earlier notes describe historical builds.

# Nintendo 64 | Build 19 provider checklist

## Delivered

- [x] Extended Berri’s field within the existing 21 playable areas. Only recording one was used. Selected evidence through frame 56815 is logged in lesson_evidence.csv.
- [x] Hold L and R and tap Z from the opening. After the sampled approach, hold Z and tap C-left to charge. Hold C-up and move the stick to look. Tap C-down to toggle zoom.
- [x] Added trunk collision. Press R in the field for a nighttime preview. Hold Z and tap B to call the purple companion. Press B while holding C-down to reset. Start exits.
- [x] Captured 16 emulator screenshots and a silent 19-second preview. No new audio was included.
- [x] Checked 484 lesson samples in order, 500 opening pictures and audio buffers, gallery navigation and restart. Sanitizer tests passed for 8400 renders and 100000 movement ticks. The program has 4304 bytes free and the packed data has 10135080 bytes free.

## Still open

- [ ] Verify acorn recovery, sign text, branch behavior, nightfall trigger, companion identity and combat. R is a review shortcut. Following distance, collision bounds and camera motion are estimates.
- [ ] Continue recording one after frame 56815 and revisit gaps. Establish paths from continuous movement before linking levels.
- [ ] Replace projected cutouts and sampled playback with measured 3D models, surfaces, animation and continuous play. Check each frame for visual discrepancies and recording artifacts.
- [ ] Finish the first recording before using recording two for corroboration, extra content and isolated music and effects. Verify all sound triggers and exclude human voices and recording noise throughout.
- [ ] Test on physical Nintendo 64 hardware. Exact original timing and fidelity remain unverified.

The preview covers VI samples 3518 through 4657 at 60 Hz. input_sequence.inc drives this test. Earlier build notes describe historical behavior.

## Build 18 | Berri and the pumpkin

Hold L and R and tap Z from the opening or gallery for direct review. Alternatively open the book with L and Z, choose Berri with Right and A, complete the hillside prompts and press R. Both are review shortcuts. They do not represent verified level exits.

The lesson plays for about 58 seconds. The wall, stump, stream, mat and scarecrow greeting are sampled from recording one. Control resumes at the pumpkin. Start on the ground, hold Z and tap C-left to charge. The initial facing direction aims at the pumpkin. Use the stick or D-pad with the same combination to choose a direction. A jumps. B with C-down resets the practice field. Start exits. A hit makes the pumpkin recoil and clears the prompt. No reward or new level is assigned. The earlier Z and B prompt still only advances the tutorial.

lesson.py samples 484 images at 240 by 135 from frames 51800 through 53249 in increments of three. training.py extracts textures and masked sprites including later reference views. lesson_evidence.csv records these separately. The camera, charge duration, dust, rebound and spacing are estimates. The separate practice area is a projected prototype. The moving approach is recorded playback. Full 3D meshes, continuous traversal, character-specific abilities, sound triggers and hardware tests are pending.

The opening and first reward now use LZ4 HC for every picture. The earlier stereo PCM expansion is unchanged. The first opening image is decoded before display starts. The compiler uses size optimization with local speed optimization for decompression. check_clips.py validates all indexed images, the Berri banks and all 1010 full-size opening and reward images. verify_lesson.py checks the instrumented emulator capture. input_sequence.inc demonstrates the direct shortcut. berri_sequence.inc retains the previous book test. The preview contains VI samples 30 through 4109 at 60 fps with no audio stream.

## Build 17 | Character book and Berri hillside

During the opening or gallery hold L and tap Z. Press D-pad Right for Berri or Left for Conker, then A. B or Start cancels the book. Conker launches the existing opening field. R with Z still launches the separate barn test.

Berri starts with a silent 38.4-second sampled sequence. When the Zookie reminder appears, move Up. Hold Z and press B to acknowledge the next prompt. Tap C-right or C-left to change between three fixed views. The directional axes turn with each side view. A jumps. B with C-down resets this hillside. Start exits. Her progress stays separate from the other route.

The arrival uses 160 indexed images sampled every sixth frame from 50455 through 51409, after two selectable book stills. Source images include a white flash. The player reads the compressed sequence and reuses the two field banks for three projected backgrounds, grass, eight character poses, flowers and tutorial images. The sampled conversation and flyover use recorded images. Free movement begins on the hillside. There is no confirmed Zookie ability or active connection into the barn. The character scale, pickup locations, camera directions and controls remain estimates. Do not treat clip order as physical adjacency.

berri_evidence.csv records observations and limits. input_sequence.inc drives this build. barn_sequence.inc contains the prior barn test. verify_berri.py checks the two book views and all arrival frames. switch_test.py writes simulated port 1 controls without arguments and checks the resulting framebuffer file when given its path. The preview uses VI indices 23 through 3082. The white selection flash is visible in the preview.

## Build 16 | Cage and pumpkin

Hold R and tap Z from the opening. Walk Up to the guard, jump with A and tap Z before landing. Walk Up to enter the blue doors. Release Up during the transition. Inside, walk Up against the cage and hold Up while jumping with A. Jump again on top. The bars stay closed.

Walk Down off the cage toward the entrance. Move Right to line up with the right crate. Hold Up against the crate and jump forward with A. Once on top, jump again and press Z in midair to break it. The pumpkin bounces along the floor. Contact causes knockback and changes the energy acorn. B with C-down resets this room. The left crate still leads to the upper route. Start returns to the gallery.

The game recording shows the cage intact and a burst of wood followed by the pumpkin. A roof beam obscures the exact point of impact. The choice of crate, controls, 46-unit roof, damage model, patrol and cooldown are estimates. No release mechanism, defeat sequence or return door is established. See barn_evidence.csv for observations and uncertainties through the recording cut. No audio from this section has been imported.

loft.py stores the pumpkin, in-game acorn indicator and debris in the existing loft bank. pumpkin.h handles movement and contact. barn.h draws the encounter. field.h handles platforms, transition state and stomps. player.c accepts airborne Z inside the barn. The input_sequence.inc file drives the Build 16 test. loft_sequence.inc preserves the previous test. The 37-second preview is a simulated controller run sampled at 60 vertical interrupts per second from indices 40 to 2259. It has no audio track. The older controls and behavior below describe earlier builds.

## Build 15 | Barn rafters

From the opening, hold R and tap Z. Walk Up to the guard, release Up, jump with A and tap Z while airborne. Walk Up through the pickup and door. Release Up during the crossing. Inside, move Left until aligned with the left crate and jump forward with A and Up. Stop on top. Tap A again to enter the shutter walkway. Walk Left, Down along the end beam, Right over the crate using A, then Up. Stepping into the central gap returns you to the lower room. B with C-down resets the current area. Start exits the test.

The overhead camera, crate-to-walkway switch, central drop and relative positions are approximations for testing the route. The fixed view compresses the space between the beams. Three pickups represent visible acorns. The model does not resolve every acorn or original trajectory. The hillside path is still unlinked. Only recording one was used. This is a reconstruction in C and MIPS assembly with projected textures and sprites. There are no recovered original meshes or original engine files.

The loft shares RAM at 0x80090000 with the earlier route. Launching the field reloads the correct bank. The 350 indexed images in two prize sequences and the doorway are compressed independently with LZ4 HC and padded to eight bytes. The program stores each padded length in 16 bits. Run python3 check_clips.py and python3 check_rom.py after building. The new input_sequence.inc exercises the loft in the instrumented emulator. screens.sh expects the framebuffer converter and switch dump as its two arguments. Build 14 notes below describe the previous test.

## Build 14 | Barn review

Hold R and tap Z during the opening or gallery. Walk straight Up until the guard stops you. Release Up, jump with A and tap Z in the air. Walk Up to collect the green drop and enter the central blue doors. Release Up during the crossing. Inside, move sideways to align with a crate and jump forward with A and Up. Land near the acorn. B with C-down resets the current room. Start returns to the gallery. Z alone from the opening launches the earlier route.

This is a review shortcut. L and R area cycling is disabled here. The exterior and interior occupy slots 16 and 17. Only the door connects them. The pickup shows recorded text. No health meter or confirmed healing amount is implemented. Guard collision, the door condition, floor heights and prop spacing are provisional. The cage blocks movement. It has no interaction yet.

barn.py derives a mirrored facade, repeated wall and ground patches, a masked enemy, pickup, cage and text from the first upload. The crate and acorn materials are reused from the earlier room. The field uses projected surfaces, textured box faces and character sprites. The crossing uses 22 indexed 184 by 104 views from frames 44080 through 44143 at three-frame intervals. No new audio is included. This is a partial reconstruction with visible seams, reduced resolution and estimated physics. Full mesh geometry and original engine behavior remain unresolved.

The barn and trail share a 161792-byte RAM bank reloaded on field launch. controls.c compiles the scripted controller words from input_sequence.inc. verify_barn.py accepts a framebuffer or VI dump from vi_capture.c. The simulator used a modified dummy controller on port 1 reading little-endian words from /tmp/controller. Earlier test logs refer to their respective builds. Hardware remains untested.

## Build 13

Complete the scarecrow lessons described below. Close the second book with A. Follow the short recorded views and walk Up across the stream to the carpet. Tap L when prompted to select the slingshot. This stores selection only. Firing has not been implemented. A or B advances the lesson views or you can wait. Walk Up to the far edge to enter the frog lesson via a shortcut. After training, R from the practice field also goes to the carpet.

Hold Up against the first stone and tap A. Tap A again as you land on the low step to clear the high riser. If you miss, jump in place against the high step and tap A on landing. Jump again to reach the final platform and approach the center. The blue present plays the third reward and opens the Hop To It spread. Progress is session-only.

The control window after landing is five subsequent simulation ticks. The three top surfaces are at 28, 84 and 98 world units. The jump speeds and stair geometry are estimates. Source images show a longer curved course and moving stones. The playable version uses a straight staircase with fixed heights. It omits the intervening walk through the earlier areas. Ten guided views are sampled stills. The field uses projected textures and sprites. See geometry_references.csv for the later full 3D phase.

jumps.py samples the first upload through frame 41130. The third prize contains 160 indexed images sampled every third source frame from 40610 through 41087. Timing for both later prizes uses four measured display intervals. verify_jump.py checks the dialogue, prize and book against framebuffer switches or VI samples. jump_sequence.inc contains the Build 13 test controls. The 57-second silent preview uses VI samples 3244 through 6663. The second recording remains deferred.

layout.py compresses the gallery and tree images individually with LZ4 HC and checks each block by decoding it. player.c decodes the trusted packaged blocks on the VR4300. Compression scratch begins at physical 0x20000. The 69632-byte jump texture bank starts at 0x40000. The original source video is only needed to regenerate converted banks. For a quick rebuild follow the Build 11 instructions.

## Build 12

Press Z from the opening and tap R three times. Press B near the scarecrow. Move left to the pumpkin, jump with A and stomp with Z in the air. When the next pumpkin appears, jump near it and tap B while airborne. Run toward each moving pumpkin and tap B while moving to spin. The blue present appears behind and to the left of the scarecrow. Approach it to trigger the second reward. The book opens automatically. A or B closes it. Hold B and tap C-up to reopen. The new page assumes the earlier reward was collected in story order. Progress lasts until reset or field exit.

The combat sequence uses three static close-ups from frames 33300, 34200 and 36000, dismissed with A or B or after 69 simulation ticks. The next 168 indexed reward pictures sample frames 36152 to 36653 every third frame at 184 × 104. The book uses 36675. The timing target is 20.16 seconds. In Build 12 at 60 VI samples per second the observed interval from the first reward image to the book was 19.38 seconds. The 54-second silent preview uses VI samples 120 through 3359 of a single run. The screenshot index counts framebuffer switches. verify_combat.py accepts either dump format. It checks all three lesson views, the reward images and the book.

The previous two cleaned clips use identical channels. layout.py checks both and stores one. queue expands backward into the same audio buffer before submitting it. check_rom.py checks the decoded samples against the approved files. The emulator tests compare queued stereo bytes. The field, combat lessons and second reward remain silent.

The combat bank contains a page, prompts, present and pumpkin at RAM 0xd0000, three close-ups and a streamed reward clip, followed by waterfall and grass textures loaded at 0xf3000. The terrain projection, attack windows, target motion and position of the reward are estimates. geometry_references.csv lists source views for the later full 3D phase.

## Build 11

For a quick rebuild use the included converted banks with Python 3, NumPy, liblz4.so.1 (tested with 1.10.0), flock and the cross compiler listed below. Run `sh build.sh`, then `python3 check_rom.py` and `sha256sum -c SHA256SUMS`. Regenerating visual banks from the first upload is optional.

After the timber bridge, walk past the sign on its left. Holding Up down the middle takes you through the fork to the scarecrow. To return to the windmill, move right onto the paving before reaching the far edge. The scarecrow invitation lasts 84 simulation ticks. A or B dismisses it early. Follow the tracks to the far edge, release Up when the punch prompt appears and press B.

route.py uses the first upload only. Frame 29650 supplies the sign and hill. Frame 30350 supplies the fork, 30700 the field and soil, 30800 the invitation and 31000 the footprints. The renderer projects grass, paving and furrows onto slopes. The sign switches depth order as the player walks past. The sky and distant buildings use flat views, with nearby samples filling areas obscured by the recorded sign and scarecrow. The new bank loads at 0x90000. The former gallery sequence is reduced to its invitation frame. The training area is reused and its layout differs from the later camera view in the footage.

The opening and reward use cleaned signed 16-bit big-endian dual mono PCM at 32 kHz. The included banks are authoritative. For optional audio analysis in an isolated Linux environment, run audio_source.py with the first video, separate.py with the official Demucs htdemucs 955717e8-8726e21a.th weights, then filter_audio.py. These scripts use fixed temporary names in /tmp. Use Python 3.12, NumPy, SciPy, torch and torchaudio 2.8 CPU and Demucs 4. The filtered results are /tmp/f1.pcm and /tmp/f2.pcm. The build never reads the temporary source mix. Review every future change for speech before updating the approved digests. Source separation attenuates overlapping instruments. The ending of the reward is silent from 16.35 seconds.

The silent preview covers vertical interrupts 60 through 2219 from a single emulator run at 60 samples per second. The image is the centered game picture. controls.c replays input_sequence.inc in the test harness. The screenshot numbers count framebuffer switches rather than vertical interrupts. verify_guide.py checks the dialogue image in a switch dump. The reward test sets REWARD_RUN=1 in the instrumented core harness.

## Hillside and timber bridge

Press Z from the opening, then tap L twice to enter the hillside directly. Hold Up to climb through the three acorns. Keep moving forward across the planks to collect a fourth acorn and reach the sign. Walk down to retrace the route. The pickups stay collected until reset or field exit.

To approach from the windmill instead, tap L three times from the starting hill and walk right until the scene changes. Release Right when the trail appears. Walk Down at the near end to return to the previous area.

## Windmill Glade

Press Z from the opening, then tap L three times to reach the windmill directly. At the door press B for the guide, then B again before the first message expires. Hold Up until stopped by the door. Keep holding Up and press A to jump onto the roof. Walk back with Down to descend. The door stays shut.

For the longer route tap R six times from the hill to reach the lakeside. Walk up to the gift. After the reward hold B and tap C-up to open the Windmill Glade book. Close it with A or B. Continue forward across the bridge.

## Earlier encounters
 
Press Z, then tap R four times to go straight to the tree. Press B at the spawn to grab its nose. When the blue A prompt appears, press A to launch. Steer with the stick or D-pad. Hold Up after landing to reach the water. Another B interaction near the tree skips the lesson until a reset or exit.

Press Z from the opening. Hold Up to walk through the nine areas in sequence. For a shortcut press R six times from the hill, then walk forward to collect the present. The reward plays once per session. Hold C-down and press B to reset.

Use B at the hill spawn to talk to the flying guide. Press A or B to advance each line. The final press takes you to the training field. Press B while close to the scarecrow. After the punch, walk left to the pumpkin, jump with A and press Z before landing. The pumpkin breaks if you land close enough. Use L and R to visit the other areas. Acorns disappear on contact and remain collected across area changes until you reset or leave the session. There is no save file or counter.

## Controller

| Input | Effect |
|---|---|
| Z | Enter the field from the opening or gallery. While airborne in the training field, stomp. Otherwise return to the gallery. |
| Stick or D-pad | Move on the current surface |
| A | Jump or advance dialogue |
| B | Talk near the guide, advance dialogue, or punch near the scarecrow. |
| Hold C-down and press B | Reset progress in the current field session |
| L or R | Cycle through hill, bridge, crate room, training field, talking tree, water, lakeside, stone bridge, windmill, hillside and timber crossing |
| C-left / C-right | Pan camera |
| C-up / C-down | Move camera forward or back |
| Start | Leave the field for the gallery. From the gallery or opening, restart the opening. |
| A or D-right outside field | Enter gallery or advance |
| B or D-left outside field | Enter gallery or reverse |

The opening runs for 20 seconds and then shows the first still. No extra menus or instructions appear inside the ROM. Movement is silent. The pickup starts a 20.4-second clip with audio. See the checklist for remaining work.

## Build

On Linux install Python 3, NumPy, Pillow, FFmpeg, mips-linux-gnu GCC 14 and matching binutils. From this directory use the original supplied file.

```sh
src="/path/to/twelve tales Conker 64.mp4"
python3 pack.py "$src"
python3 field_assets.py "$src"
python3 actors.py "$src"
python3 extra.py "$src"
python3 water.py "$src"
python3 tree.py "$src"
python3 glade.py "$src"
python3 trail.py "$src"
python3 approach.py "$src"
python3 route.py "$src"
python3 combat.py "$src"
python3 jumps.py "$src"
python3 barn.py "$src"
python3 loft.py "$src"
python3 berri.py "$src"
python3 lesson.py "$src"
python3 training.py "$src"
sh build.sh
gcc -O2 -fno-strict-aliasing -fsanitize=undefined test_motion.c -o test_motion
./test_motion
```

The extraction scripts check the source digest. Color conversion may vary with FFmpeg version. The bundled public-domain IPL3 compatibility loader comes from https://github.com/DragonMinded/libdragon/tree/trunk/boot/bin. Its header permits zero checksum words. The program is linked at 0x80000400. Build 28 stores compressed field data starting at ROM offset 0x20000 and expands them to physical 0x220000. At ROM offset 0x100000 the packed bank stores 500 opening records, 510 reward records, 50 compressed gallery views, one guide image, the route bank, the lake and water textures, the tree bank, the glade bank the trail, combat, jump and barn banks. layout.py generates the offset table before compilation.

## Implementation and tests

The VR4300 CPU projects sloped ground and a vertical background from two outdoor source views, using a fixed-point texture increment per scanline. Each view is a separate area. X and Z determine the projected position and size of the character billboard. A timer advances physics at a nominal 30 ticks per second. Drawing uses two 320 × 240 framebuffers with a centered 320 × 180 image. Cached writes are flushed before display. The camera range avoids exposing unseen areas. No original polygons or gameplay code are present.

The Build 08 emulator preview recorded the central picture at 2,160 consecutive vertical interrupts, encoded at 60 fps with nearest-neighbor enlargement. The test core had a callback in new_vi and a simulated port 1 input plugin. The gallery regression script takes two temporary little-endian 32-bit word dumps, first the 115200-byte picture on each buffer switch and then the 5120-byte PCM blocks as queued. The regression and field exercises were separate runs. Temporary dumps and emulator binaries are excluded.

## Crate room and screenshots

Press Z from the opening, then R twice to reach the crate room. Walk right until the crate blocks movement. Jump while holding right and release near the center of the crate. Landing near the acorn collects it. C-down plus B resets the field session. Press L twice to return to the hill from the room.

Room textures use the crate, wall and stone paving visible in frame 47900 and the acorn from frame 44700. The acorn placement and dimensions are a test of the interaction, with estimated values. The front idle pose cycles through four further traced poses. The character remains a camera-facing sprite.

To export screenshots from an equivalent framebuffer dump, compile capture.c with gcc -O2 capture.c -o capture, then run bash screens.sh ./capture /path/to/dump. Each record must hold 28,800 little-endian 32-bit words representing the active picture, with a record at every change of the displayed framebuffer starting with opening frame zero. The included poll sequence is the body of the dummy controller test function after clearing the button state. The indices are specific to this run. The screenshot ZIP contains the selected outputs and index, excluding emulator overlays and letterbox bars.


## Build 04 source references

actors.py uses guide footage from frames 2687–2905, the scarecrow at 12100, a punch pose at 12781, recorded prompts at 12912 and 13550, and pumpkin and fragment details from 13854 and 13914. Sky and ground use 13953 and 12912. The five speech textures retain the recorded letterforms at reduced resolution. Their blue backing and line timing are reconstructed. The guide flutter, punch distance, reaction, pumpkin break and individual spawn locations are approximations.

The new asset bank is split between ROM offsets 0x3fd5c00 and 0x3fddc00. PI DMA joins the segments at physical address 0x30d800. The controller buffer moved to 0x3e0000. The original source video is required for rebuilding.

## Build 05 source and checks

extra.py uses frame 26099 for the background, water and cropped paving. The platform is projected from a single view. The water shifts horizontally. Two traced views alternate on the present. Entering a radius of 38 world units around (28,430) below height 34 removes the present and starts the reward. A field reset restores all pickups. Traversal order and interaction distances were chosen for testing.

Each compressed picture uses odd literal 32-bit pixel pairs and even run markers followed by the repeated pair. The marker stores twice the run length. Records align to eight bytes with a trailing 2560-byte mono PCM block. The decoder stops at 28,800 output words. Large frames use direct DMA. The scratch buffer starts at physical address 0x180000.

The Build 08 walkthrough used VI records 3 through 2162 of the field dump, with the first reward image at record 248. The preview places captured PCM at that offset and encodes AAC. verify_reward.py accepts the fieldframes, vi.bin and audio8 dumps in that order. The capture callback logs both initial audio buffers for each clip, then records address changes. The test checks converted image and audio data. Speaker latency and real hardware frame pacing remain unmeasured.

## Build 06 water route

From the opening press Z, then tap R five times to reach the water. Move with the stick or D-pad. Hold B away from the raft to dive, release to surface. Swim onto the wooden raft to ride it and press A to jump. Keep moving forward across the far boundary to reach the lakeside present. The raft carries a grounded player horizontally. Fish are decorative. No swimming audio has been isolated.

The prompt and floating pose use frame 23160. Frame 23220 provides the wake. The submerged view reflects the clear left side of 23500. Fish and bubbles use 23600 and 23750. Frame 24010 supplies the underwater pose. Surface and paddle textures come from 24100, with water reflected to cover the recorded swimmer. The raft comes from 25800. The transition depth, horizontal drift, jump and collision box are estimates. B appears in the swim prompt. Holding B to dive is a prototype control.

water.bin follows lake.bin in the packed image. The combined DMA loads 615744 bytes including the tree approach view. The first 32768 bytes of the earlier actor bank moved to cartridge offset 0x3fd5c00 to allow more program space. Use the same supplied MP4 for all eight packers.

## Build 07 tree branch

Use only the original twelve tales Conker 64.mp4. The approach is a fixed view from frame 20735. A sample from a nearby furrow covers the captured character so the playable sprite can move independently. This estimate can leave a visible seam. The trunk collision and interaction radius are inferred.

tree.py packs 152 images from frames 20778–21080, then 40 images from 21230–21308, sampling every second frame. The loop borrows a later swing because the recorded first attempt ends. Each frame has 256 RGBA5551 palette entries and 240 × 135 indices. A 30 Hz clock selects 12.5 pictures per second. The N64 reads one record into physical 0x180000 and expands it for display. The speech and guide in the close-up are part of the images. The field and lesson remain silent.

A becomes active at image 116. The game switches to a steered launch with a starting height of 38, upward speed 11 and gravity 2 per tick. The launch remains steerable for 15 ticks. These values and B to initiate are prototype choices. Walking past the tree is possible.

verify_tree.py takes the framebuffer switch dump. It checks the entire lesson and loop against independently expanded palette indices. The input sequence, source frame table and test results accompany the code. The instrumented emulator and temporary dumps are external to this archive.

## Build 08 source map

glade.py reads the first recording only. The book uses frame 27000. Stone, water and the shore come from 27440, 27600 and 27660. The entrance combines 28235, 28270 and 28750 to replace the captured player with a controllable character. The doorway, sky, sign and speech borders can show seams. The guide uses the existing wing poses and responses from 28320 and 29025. The two responses are triggered manually for testing. The tall jump approximates the roof climb visible around 28600. The bridge has a fixed ground plane and curved horizontal bounds. The camera at the entrance is fixed.

The ROM maps the 340224-byte bank into RAM at 0x1a0000. glade.h supplies rendering and field.h handles controls and collision. verify_glade.py checks the upper wall and book image using an emulator display dump. The matching test compares converted assets, without asserting original-video fidelity.

## Build 09 hillside route

The first video is the only source used. The camera, slopes, acorn spacing and connections are inferred. Frame 29238 supplies the distant hillside. Frame 29465 supplies the far side of the stream. The grass comes from 29480, the path and plank surface from 29392, and the flower group from 29025. The deck is sampled between converging edges. The water uses the earlier river texture. The route combines visible locations in two traversable scenes and omits the recorded camera detours.

The trail bank occupies 161792 bytes at physical 0x60000 after boot. The camera projects the path and player using the same terrain height. The bridge has bounded lateral movement. The new acorns occupy bits 8 through 11 of the session collection state. The entrance at the right of the windmill and the bridge exit to the original hill are prototype connections.

Build 09 includes a silent 20-second preview at 60 vertical interrupts per second from records 60–1259. The instrumented Mupen64Plus development core calls the frame callback once per vertical interrupt, marks the first gamepad present and reads little-endian control words from /tmp/controller at each port 1 poll. controls.c produces these words from input_sequence.inc. vi_capture.c is the test front end for this modified core. Emulator and toolchain binaries are external. The PNG files represent the active 320 × 180 display region. The screenshot index uses zero-based framebuffer switches. Prior release test logs retain their original scope.
