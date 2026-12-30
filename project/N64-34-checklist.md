# Twelve Tales · Nintendo 64 prototype 34

**The first recording now continues through the three rafts and back to the windmill shore.** The new playable section and timed replay cover frames 80,634–87,787, from 53:45.36 to 58:31.52 exclusive. Frame numbers start at zero. The preview runs for 4 minutes 46.16 seconds.

This is a partial reconstruction. The route uses projected 3D surfaces, jointed character models, sampled textures, background images, sprites and effects. The footage guides the camera, poses and collision shapes. Exact geometry, physics, lighting, colors and full 3D conversion remain open.

## Controller 1

Hold a direction during the opening or gallery and tap Start. Release both buttons on entry.

| Shortcut | Entry point |
| --- | --- |
| C-Left + Start | Play from the waterline |
| C-Down + Start | Play from the first raft |
| C-Right + Start | Watch the timed lake replay |
| D-pad Left + Start | Play the earlier gift and pier sequence into the lake |
| D-pad Right + Start | Watch the earlier gift and pier sequence into the lake |
| C-Up + Start | Play from the earlier pier |
| D-pad Up or Down + Start | Earlier training, live or timed respectively |
| R + Start | Returning intro and book |
| L + Start | Book selection |

1. Use the stick or D-pad. From the waterline, swim left to line up with the first raft, then hold Up toward its near edge. Hold Z to dive. Hold A to rise. Release A before tapping it again to jump out of the water.
2. Keep holding Up as you approach the lip to grab it. Tap A to pull up, or B to let go. To cross a gap, approach the far edge and tap A while moving forward. Tap A again if you catch the next edge.
3. Cross all three rafts, take the lower step and climb the high terrace. The two collectible acorns are on raft two and the high terrace. The earlier acorn visible by the bridge remains unconfirmed as a pickup.
4. Walk left off the terrace into clear water. Hold Down to swim toward the beach even after the camera turns. Rise near the sand, release A and tap it again to jump onto shore. Continue up the slope with Down. These prototype controls follow the local map axes.
5. Press Start to leave. B also leaves the replay or final hold. In live play, hold C-Down and tap B to restart the lake section from your chosen entry.

## Provider checklist

### Completed

- [x] Continue from the previous 939 gift and pier pictures. Confirm the transition and first 24 lake pictures in the emulator. Two video refreshes separated the last pier view and the first lake view.
- [x] Recreate the arch, underwater supports, coral, fish, ripples, bubbles, splash bursts, three bobbing platforms, two stone heights, waterfall, dusk and beach. The timed path includes the failed jumps and repeated climbs.
- [x] Add live depth controls, ledge grabs, release, pull-up, jumping, pickups and return to land. Test both entry points, reset and gallery exit. Complete the live route with both pickups in a simulated input test.
- [x] Run all 7,154 simulation steps, 584 additional camera checks and 50,000 mixed input steps under sanitizers. Check the earlier intro, training, gallery, field assets, book, restart, other character and pool routes.
- [x] Capture the game display without emulator controls or watermarks. Check all 32 screenshots at 320 × 180 and all 32 enlarged copies at 960 × 540 against emulator pixels.
- [x] Repack the previous filtered audio losslessly. Verify the 500 opening and 510 reward blocks against the existing samples. Recover 1,669,024 bytes before adding the lake artwork.
- [x] Log 29 visual cues and 36 possible repeats of five short sound excerpts. Keep this section and its preview silent. Mixed narration, clicks and uncertain sound sources stay out of the new section.
- [x] Review later landmarks in recording one. Compare 384 later gift frames and 141 restart frames with previous visuals. These comparisons are preparation for the remaining scenes.

### Next work

- [ ] Resume at **frame 87,788**. The first recording has 8,157 frames left, or 5 minutes 26.28 seconds. Follow the windmill slope, field, target door and return to the water. Confirm which landmarks are shared before connecting areas.
- [ ] Trace the bank, purple pad, barred opening, barn, crates and present. Keep the Barn Busters book return distinct from the earlier training page. Preserve the final restart as a separate event.
- [ ] Exclude diagnostic numbers at 95,049–95,765 and recording static at 95,802–95,803. Preserve elapsed time with a clean page hold and black interval. Stop at 95,944.
- [ ] Improve the surface transition at 80,923 and the perspective, reflections and light on the third raft at 85,839. Refine hand contacts, bank slopes, occlusion and changing depth. Replace remaining flat scenery and earlier footage-based sequences with modeled geometry where supported.
- [ ] Improve display rate and test the cartridge on physical hardware. The test emulator selected its CIC 6102 fallback.
- [ ] Finish the first recording before using the second for extra locations and sound. Verify all music and effect triggers. Isolate game-only sounds and exclude human voices, controller noise and recording noise. The older filtered opening and reward still need a final audio check.

## Verification

| Measurement | Result |
| --- | --- |
| Emulator display buffers matching the host renderer | 1,763 of 1,763, in order |
| Distinct successive pictures in the 25 fps preview | 1,763, about 6.16 per second |
| Absolute timing difference from the chosen display schedule | 3.953 ms mean, 6.67 ms maximum at nominal 60 Hz |
| Exact active-picture matches to recording one | 0 of 7,154 |
| Mean absolute RGB channel difference | 65.977 out of 255 across the central 278 × 180 pixels |
| Largest single frame difference | 80,923 |
| Most divergent section | Rafts and stone, mean 80.775 out of 255 |
| Free cartridge space | 1,497,672 bytes in the main bank, 3,928 bytes in the lower bank |

The timing measurement compares the emulator with the scheduled updates. The preview holds a picture between updates. The source comparison uses the same center crop for both images after scaling the reference to 320 × 180. The largest differences are visible in framing, water shading and the terrace. The live route responds to inputs and can take longer or shorter than the replay.

**ROM** · Twelve-Tales-N64-34.z64 · NTSC · big-endian · 64 MiB

**SHA-256** · d29f7413e3a19c475599a79bd056a14afe2e1813454dc0d987de590af46f1aaa
