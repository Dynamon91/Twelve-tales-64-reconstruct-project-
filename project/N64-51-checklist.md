# Nintendo 64 · Build 51

## Barn replay

Hold **B + C-Down** and tap **Start** during the opening or gallery. Release the buttons once the scene appears. Watch the character turn toward the camera and run to the right.

The console prepares the close-up in advance from the articulated model and the room geometry. It draws the wall, props, crate and character in separate passes. The temporary surfaces fit within the standard Nintendo 64 memory layout. Live traversal retains its own controls and camera.

## Completed

- [x] Add intermediate poses to the turn and keep the eye visible in profile.
- [x] Check the temporary surfaces against the active texture banks.
- [x] Compare the replay to the host rendering and reproduce the cartridge from a clean build.

## Open work

- [ ] Correct the downward head tilt, cheek shading and shoulder motion.
- [ ] Align the runner and foreground crate in a shared camera. Review the climb and the next crate break.
- [ ] Verify location links against the first recording before changing live traversal.
- [ ] Check the earlier audio for human voices and recording noise. The barn replay remains silent.
- [ ] Test timing, memory transfers and controller response on original hardware.

After building, run `python3 motion51_check.py` from the project directory to check the replay memory layout.
