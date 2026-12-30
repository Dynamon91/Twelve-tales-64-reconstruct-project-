# Twelve Tales | Nintendo 64 prototype 32

**Playable section** · Follow the path from the hill, cross the stream, complete the scarecrow’s four lessons, open the crate and return for the blue gift. The game holds on that view. Start or B returns to the gallery.

The new section follows frames **73,176–77,307** of the first recording, counting from zero. At 25 frames per second the scene starts at 48:47.04 and finishes immediately before 51:32.32. The 2:45.28 video shows the timed mode. Live play takes as long as the player needs. Build 32 is a partial reconstruction. The original 1.1 source, level layout and physics have not been recovered.

## Play with controller 1

Hold a direction or shoulder button during the opening or gallery, tap Start and release both buttons.

| Input | Result |
| --- | --- |
| D-pad Up + Start | Play the new section immediately |
| D-pad Down + Start | Watch the timed reenactment |
| R + Start | Run the returning intro through the book |
| L + Start | Go directly to the book |
| Left at the book, then A or Start | Choose Conker and continue from the hill into live play |
| Right at the book, then A or Start | Open the existing Berri introduction |
| B at the book or in the timed replay | Return to the gallery |
| Stick or D-pad in live play | Move along the fixed field axes. Up moves toward the training area |
| A | Jump |
| C-Down held, tap B during live play | Reset the section |
| Start in the field | Return to the gallery |

Walk up through the middle of the stream and wait for the scarecrow’s introduction. Walk close to the teacher at each new position and wait for the prompt. Hit the indicated target using the matching move. Directions below use the D-pad axes even when the camera turns.

| Lesson | Teacher and target | Action |
| --- | --- | --- |
| 1 · Punch | Ahead and left, first ground pumpkin farther left | Stop moving and tap B beside the pumpkin |
| 2 · Stomp | Right, second pumpkin slightly farther right | Jump above it with A, then tap Z in the air |
| 3 · Flick | Ahead and right, raised pumpkin to the teacher’s left | Press A and tap B near the top of the jump |
| 4 · Spin | Far left, three moving pumpkins nearer the middle | Move and tap B close to each in order |
| Crate | Back toward the crossing, slightly right of center | Jump and press Z to land on the crate |
| Reward | Return to the teacher near the center by the stream | Walk through loose ammunition on the way. Wait for the bow and gift |

## Provider checklist

### Implemented and checked

- [x] Continue from the returning storybook and hill without the Build 31 stop. Preserve the earlier book selection and gallery exits.
- [x] Add a projected 3D field, stream, mill, sign, articulated character and teacher models, attack poses, pumpkins, moving targets and breakable crate. Use material samples and dialogue from the first upload.
- [x] Run all 4,132 simulation ticks in the timed route. Register six pumpkin hits and one crate hit. Scatter five pickups and collect four in the replay. Prevent collecting the same pickup twice.
- [x] Exercise live movement, misses, wrong attacks, waiting, reset and the route through the gift using the host simulation. Check 20,000 additional mixed input ticks.
- [x] Verify 1,006 submitted pictures against the host renderer in the instrumented emulator. Check live entry, movement, reset and exit on the ROM. Verify the 803 preceding story and hill pictures and entry into this field.
- [x] Check the previous opening, gallery, earlier lessons, pool and book choices. Verify 36 compressed banks. Package the C and assembly implementation, asset banks, build tools and timing tables.
- [x] Export 24 emulator screenshots at 320 × 180 and 960 × 540 and check both sets against the display buffers. Capture the video with no emulator interface, external labels or audio track.
- [x] Keep the new field silent. The last audio buffer change at startup occurred before the new section began. Keep the second upload out of this build.

### Outstanding

- [ ] Continue at frame **77,308** with the flash and gift transition. Check the subsequent storybook, lake, raft and barn material in recording order. No new level link or weapon unlock has been assumed.
- [ ] Correct camera framing, relative scale, colors, poses, intersections, seams, floating details and dialogue edges. The moving guide, birds, particles and some backgrounds still use flat images. Earlier sections also use sampled pictures. Full 3D coverage remains incomplete.
- [ ] Increase the number of distinct rendered pictures and repeat the comparison against the first recording. Improve the live camera and calibrate movement, target distances and collision timing against additional views.
- [ ] Check the end of the first recording. Omit diagnostic text at 95,049–95,765 and static at 95,802–95,803. Preserve the timing of the gap and the final restart at 95,804–95,944. No credits sequence is confirmed. There are 18,637 source frames from the next cut to the recording boundary.
- [ ] After finishing the first recording, compare the second upload for matching landmarks and new scenes. Keep uncertain level entrances separate. Review each audio cue against the supplied tracks, isolate game sounds and reject human speech or external noise. The older filtered opening and reward still need a complete listening check.
- [ ] Test boot, controller response, audio and performance on a physical Nintendo 64. The instrumented emulator selected CIC 6102 as a fallback for the unfamiliar boot code.

## Evidence and limits

| Measurement | Result |
| --- | --- |
| Preview | 4,132 frames at 25 fps, 165.28 seconds, video only |
| Display changes including the initial view | 1,004, about 6.1 distinct pictures per second on average |
| Absolute deviation from scheduled picture changes at nominal 60 Hz | 4.011 ms mean, 6.67 ms maximum |
| Pixel comparison with the first recording | 0 of 4,132 exact matches in the measured area |
| Mean absolute channel difference | 59.701 out of 255 across the central 278 × 180 pixels |
| Largest measured difference | Frame 77,305 |

The timing check compares the emulator’s display switches with the prototype schedule. The separate pixel test compares each preview interval against the uploaded footage. The schedule can be accurate while the rendered scene looks different. The game uses estimated positions, movement and local trigger distances. The order follows the recording. The locations do not establish connections to other levels.

The timed route follows programmed waypoints and action cues through the live simulation. The dialogue bubbles and ammunition counter are game elements. The video and screenshots come from the ROM’s display buffers. The preview repeats images between display changes and uses nearest-neighbor enlargement.

**ROM** · Twelve-Tales-N64-32.z64 · NTSC · 64 MiB · big-endian

**SHA-256** · 74b39b1d11d61e2ee8e81ed65c9c82454290705f6c7de5a24100c7da92a5ecee
