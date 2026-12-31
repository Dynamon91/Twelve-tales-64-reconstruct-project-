# Twelve Tales: Conker 64

**A footage-based reconstruction for Nintendo 64**

This independent preservation project studies how *Twelve Tales: Conker 64* looked and played. It uses recorded gameplay to reconstruct character movement, camera behavior, environments and interactions in a program that targets the Nintendo 64.

The project has two ways to explore a scene. **Live play** lets you test movement, collisions and possible routes with a controller. **Timed replay** follows the recorded actions so you can compare camera angles, animation and event timing against the same source frames.

[Build instructions](#build-and-verify) · [Controller guide](#controller-guide) · [Development checklist](project/N64-51-checklist.md) · [Technical notes](project/README.md)

## Current status

The barn replay now renders the turn in finer steps. The console draws the close-ups in advance from the articulated model and the room geometry. See the [Build 51 checklist](project/N64-51-checklist.md).

**Verification data.** The source code and cartridge checksums are current for Build 51. The public CSV files retain the Build 42 measurements. The new frame-level comparisons are kept in the private verification archive. They are unnecessary for building the cartridge.

**Build 51** is a playable research prototype. Work on the first recording has reached its last frame, partway through a restart. The recording leaves parts of the world, progression and game rules unresolved.

| Area | Current implementation |
| --- | --- |
| Gameplay | Playable sections include the training grounds, windmill, lake, rafts and barn. The latest route connects the shore to the hive, bridge, second swim and barn entrance. |
| Graphics | A software renderer draws textured geometry and articulated characters. Some scenery, effects and book sequences still use flat or sampled images. Model proportions, lighting and camera alignment remain in development. |
| Audio | The opening and reward use filtered audio. The latest route stays silent pending review of the source mix for human speech, recording noise and individual game sounds. |
| Verification | The cartridge image builds reproducibly. Controller paths and framebuffer output have been tested in an instrumented emulator. Physical Nintendo 64 testing is pending. |

## How scenes are reconstructed

Each scene starts with visible landmarks and a sequence of recorded actions. The project tracks source frames, estimates positions and camera angles, then tests whether the resulting geometry supports those actions in live play. The [geometry notes](project/geometry_references.csv) distinguish observed landmarks from open questions.

For example, the player approaches a door marked with a target and then turns away. The prototype keeps that door closed. Later, the footage shows a blue door opening into the barn, which provides evidence for a playable connection. At frame 92,906 the lower crate remains visible after the landing. The replay now tracks three breaks and cues the gift separately. The four-crate rule in live play remains a hypothesis.

The last section spans frames **87,788–95,944** of the first recording. Its [event log](project/last_events.csv) tracks 54 visual cues. The [scene comparison](project/last_report.csv) measures image differences separately from timing. A replay can reach a cue on time while the geometry or animation still needs correction.

## Build and verify

The [project directory](project/) contains the C and MIPS assembly source, build scripts, prepared asset banks, test programs and verification records. The three largest data banks are stored as lossless XZ files in [banks/](banks/). The [restore script](restore_banks.py) expands them into the project directory and verifies their SHA-256 checksums. The source videos are unnecessary for a standard build.

Use Linux with a big-endian MIPS cross-compiler, GNU binutils, Python 3, NumPy, the LZ4 shared library, `flock` and `sha256sum`. The reference build uses `mips-linux-gnu-gcc-14` and `mips-linux-gnu-objcopy`. The host tests also require GCC with AddressSanitizer and UndefinedBehaviorSanitizer.

Run these commands from the repository root. You can repeat the restore step safely. It checks existing data and stops if it finds local changes.

```sh
python3 restore_banks.py
cd project
sh build.sh
python3 check_rom.py
python3 check_clips.py
sha256sum -c SHA256SUMS
sh test35.sh
```

The build produces `project/Twelve-Tales-N64-51.z64`, a **64 MiB big-endian NTSC** cartridge image. The [checksum manifest](project/SHA256SUMS) covers the cartridge, compiled program and data banks. The reference cartridge SHA-256 is

```text
eeee3c639032da325bf61430376aff7700ff99a8599b4e8e32c52fd1827f4c53
```

See the [technical notes](project/README.md#emulator-verification-and-capture) for the emulator configuration and separate replay tests.

## Controller guide

Use controller port 1. During the opening or gallery, hold the listed buttons and tap **Start**. Release the buttons once the scene appears.

| Starting point | Live play | Timed replay |
| --- | --- | --- |
| Windmill hill | A + Start | B + Start |
| Hive | A + C-Up + Start | B + C-Up + Start |
| Barn interior | A + C-Down + Start | B + C-Down + Start |
| Lake | C-Left + Start | C-Right + Start |
| Training grounds | D-pad Up + Start | D-pad Down + Start |

On the windmill route, move with the control stick or D-pad. Press **A** to jump and **B** to spin. In the water, hold **Z** to dive or **A** to rise. Press **Start** to return to the gallery. The [full controller guide](project/README.md#controller-1) covers additional entry points and reset controls.

## Development priorities

1. Refine the character models, movement, camera framing and lighting against matching views in the recording.
2. Align the barn walls, rafters and crates, then refine underwater depth and platform placement.
3. Improve animation smoothness and test the connected routes on Nintendo 64 hardware.
4. Isolate game audio and verify event timing while excluding human speech and recording noise.
5. Compare the second recording against established landmarks before adding rooms or changing level connections.

## Project history and attribution

Build numbers identify milestones in this independent reconstruction. The implementation is based on footage, and the original source code and internal level data remain unavailable.

This project is unofficial and has no affiliation with Rare, Nintendo or Microsoft. The IPL3 compatibility loader comes from [libdragon](https://github.com/DragonMinded/libdragon/tree/trunk/boot/bin). Its [license](project/Libdragon-LICENSE.md) is included with the build inputs.
