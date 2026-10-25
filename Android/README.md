# Android build and device guide

This is the native ARM64 prototype documented in `../CLAUDE.md`. Commands below use an existing SDK/NDK/JDK. They do not install SDKs or download game assets. The original tested host is macOS ARM64; Linux host packaging paths must use its NDK prebuilt directory. Windows host building is not validated.

## Dependencies and provenance

**Clarity → World detail / sound** controls environmental reverb/muffling,
normal-map surface detail, optional parallax and headphone HRTF. Intent extra
`worldFeatures` uses bits 1/2/4/8 respectively and does not save an override.
See [WORLD-FEATURES.md](../Docs/RunePort/WORLD-FEATURES.md) for original-code
provenance, the limited material selection and measured performance costs.

The **Clarity** menu defaults to Low adaptive sharpening, 16x filtering and Low
shadow/midtone lift. It has independent settings and an Original comparison.
See [CLARITY.md](../Docs/RunePort/CLARITY.md) for rendering details and evidence.
For reproducible launches, integer intent extra `clarity` overrides preferences:
`0` restores Original and `13` selects Low / 16x / Low. It does not alter the
separate bloom/color or native/upscaled preferences.

- SurrealEngine base: `a041728695b929fb51b019f8387bb42cc19cbf19`.
- SDL2: release-2.32.10, exact commit `5d249570393f7a37e037abf22cd6012a4cc56a71`.
- NDK `27.0.12077973`, ABI `arm64-v8a`, Android API 28.
- Android platform SDK 35 and build-tools **36.0.0** (packager currently expects those exact directory names).
- JDK 21, CMake, Python 3, C++20 host compiler.
- Host desktop configure dependencies: see `../Docs/Building.md`. macOS configure fetches hash-pinned MoltenVK 1.4.2.
- Python game analysis dependencies are separate, in `../Tools/RuneRecovery/requirements.txt`.

## Build native libraries and diagnostic executable

From the repository root, set paths for the local machine:

```sh
export RUNE_SDK=/opt/homebrew/share/android-commandlinetools
export RUNE_NDK="$RUNE_SDK/ndk/27.0.12077973"
export RUNE_JDK=/opt/homebrew/opt/openjdk@21
export RUNE_SDL=/absolute/path/to/SDL2
```

For a new SDL checkout (skip if the pinned local checkout already exists):

```sh
git clone --branch release-2.32.10 --depth 1 https://github.com/libsdl-org/SDL.git "$RUNE_SDL"
git -C "$RUNE_SDL" rev-parse HEAD
# Expected: 5d249570393f7a37e037abf22cd6012a4cc56a71
```

Cross compilation requires a **host** zipdir utility. The original Mac already has it at `build/zipdir`. On another host:

```sh
cmake -S . -B build-host -DCMAKE_BUILD_TYPE=RelWithDebInfo
cmake --build build-host --target zipdir -j6
export RUNE_HOST_ZIPDIR="$PWD/build-host/zipdir"
```

Or reuse the original Mac's built utility:

```sh
export RUNE_HOST_ZIPDIR="$PWD/build/zipdir"
```

Configure/build (SDL is provided separately; configure downloads the SHA-256-pinned AndroidX frame-pacing 2.1.3 AAR from Google Maven):

```sh
cmake -S . -B build-android \
  -DCMAKE_TOOLCHAIN_FILE="$RUNE_NDK/build/cmake/android.toolchain.cmake" \
  -DANDROID_ABI=arm64-v8a -DANDROID_PLATFORM=android-28 \
  -DCMAKE_BUILD_TYPE=RelWithDebInfo \
  -DSURREAL_ANDROID_SDL_SOURCE="$RUNE_SDL" \
  -DSURREAL_HOST_ZIPDIR="$RUNE_HOST_ZIPDIR"
cmake --build build-android --target runeclassic SurrealEngine -j6
```

RelWithDebInfo uses `-O2`; debug symbols do not mean the engine is unoptimized. `runeclassic` produces the Activity's shared native entry library; `SurrealEngine` produces a standalone executable used for rooted headless probes.

## Package the APK

```sh
python3 Android/build_apk.py \
  --sdk "$RUNE_SDK" --java-home "$RUNE_JDK" \
  --sdl-source "$RUNE_SDL" --build-dir "$PWD/build-android" \
  --strip "$RUNE_NDK/toolchains/llvm/prebuilt/darwin-x86_64/bin/llvm-strip"
```

On a Linux host, use `linux-x86_64` in the strip path. Output: `build-android/apk/rune-classic-prototype.apk`. The packager compiles the SDL Java Activity, builds DEX/resources, includes the native libraries and engine PK3/licenses, aligns and signs the APK, then verifies its signature. It uses the local `build-android/apk/debug.keystore`, generating one only when absent.

The existing device installation uses the original Mac's local development key. That key is excluded from GitHub. A different key will not update the installed app with `install -r`; preserve data and reuse the local key. Do not uninstall an existing data-bearing prototype without a backup and user agreement.

## Install and provide the user's original assets

```sh
adb devices -l
export RUNE_DEVICE=99cc517a
adb -s "$RUNE_DEVICE" install -r --no-incremental build-android/apk/rune-classic-prototype.apk
```

The device may need to be unlocked to accept the ColorOS installation prompt. The first wireless/incremental installation waited indefinitely; USB plus `--no-incremental` worked. Do not disable global installation verification settings.

The app needs the user's game folder in its own private `files/game` directory. On the current OPPO this import is **already complete**. `import_game.py` performs the same root-assisted copy for a fresh installation and refuses to replace an existing copy:

```sh
python3 Android/import_game.py --device "$RUNE_DEVICE" \
  --source '/data/user/0/com.droiddeck.launcher/files/linuxfs/root/.local/share/Steam/steamapps/common/Rune Classic'
```

It reads the source and writes only the new prototype's data directory. It does not delete/reconfigure DroidDeck or alter original saves. A future user-facing asset picker is not implemented.

## Launch and inspect

Normal icon launch starts DM-Hildir, no frame limit, saved Native/Upscaled quality (Native initially), 120 FPS Swappy pacing with mailbox presentation when supported, a 120 Hz request, 4x MSAA and CPU/GPU overlap. The independent Original/Enhanced choice also persists. See `../Docs/RunePort/UPSCALING.md` for comparison controls, pacing integration and measured limits. This OPPO additionally has a Rune-only 120 Hz refresh rule; see `../Docs/RunePort/PERFORMANCE.md`. Controls: arrows move, right-side drag looks, Attack/Jump/Block/Menu buttons. Validation coverage is in CLAUDE.md.

The top-right **Original / Enhanced** button switches the Vulkan visual preset during gameplay. Enhanced computes quarter-resolution glow while preserving the native-resolution game scene. It adds restrained highlight bloom (threshold 0.85, intensity 0.18, blur sigma 0.9), 3.5% extra contrast and 3% lower saturation. Original uses the unchanged renderer settings; switching does not edit game INIs. The button remembers your selection in this prototype's private preferences. The counter below it is **engine FPS**, averaged over roughly one second; it is not the display refresh rate or unique presented FPS. It resets briefly when switching modes.

Launch with `--ez enhanced true` or `--ez enhanced false` for a controlled comparison independent of the saved button preference. Desktop Vulkan accepts `--visual-enhanced=1` / `0`. Default for a fresh installation is Original. Resolution, anti-aliasing, frame pacing and device refresh policy are identical in both modes. See `../Docs/RunePort/VISUAL-COMPARISON.md` for device results and limitations.

Force-stop **only this prototype** before changing launch extras; otherwise Android may deliver the new Intent to the existing Activity without restarting the engine.

```sh
adb -s "$RUNE_DEVICE" shell am force-stop org.runeclassic.port
adb -s "$RUNE_DEVICE" shell am start -n org.runeclassic.port/.MainActivity \
  --ei frames 120 --es map DM-Hildir.run
adb -s "$RUNE_DEVICE" shell run-as org.runeclassic.port cat files/native-run.log
adb -s "$RUNE_DEVICE" exec-out run-as org.runeclassic.port cat files/frame.ppm > frame.ppm
```

A bounded run intentionally exits after the requested frames. Use `--ei frames 0` for interactive testing. Private paths:

- `files/native-run.log`: stdout/stderr (replaced each launch).
- `files/frame.ppm`: last bounded framebuffer capture.
- `files/game`: separate original asset copy and prototype game configuration/saves.
- `files/config/SurrealEngine`: engine local configuration/log path.

Automated movement test:

```sh
adb -s "$RUNE_DEVICE" shell am force-stop org.runeclassic.port
adb -s "$RUNE_DEVICE" shell am start -n org.runeclassic.port/.MainActivity \
  --ei frames 240 --ei forward 120 --es map VillageRuin.run
```

Controlled attack test (test fixture, not an enemy):

```sh
adb -s "$RUNE_DEVICE" shell am force-stop org.runeclassic.port
adb -s "$RUNE_DEVICE" shell am start -n org.runeclassic.port/.MainActivity \
  --ei frames 240 --ei fire 60 --es target Stool --ez traceCombat true --es map DM-Hildir.run
```

Repeat without `--ei fire 60` for the no-attack control. Expected final `destroyed=1` for attack, `destroyed=0` for control. The fixture is only spawned when the `target` extra is supplied.

Frame-time test:

```sh
adb -s "$RUNE_DEVICE" shell am force-stop org.runeclassic.port
adb -s "$RUNE_DEVICE" shell am start -n org.runeclassic.port/.MainActivity \
  --ei frames 600 --ei profile 480 --ei forward 560 --es map DM-Hildir.run
```

`profile` collects the requested number of samples after 60 warm-up frames. Log markers: `RUNE_PROFILE`, `RUNE_RENDER_PROFILE`, `RUNE_VULKAN_PROFILE`. `fence_ms` is the remaining CPU wait when retiring a submission, not total GPU work; timestamp intervals are reported separately. Timing queries are enabled only when profiling.

Diagnostic extras:

| Extra | Meaning |
| --- | --- |
| `--ei seed 1` | Reproducible random seed; normal launch uses time-based randomness |
| `--ei overlap 0` | Restore synchronous CPU/GPU operation; Android default is 1 |
| `--ei mailbox 0 --ei vsync 1` | Force the legacy FIFO selection; Android mailbox preference defaults to 1 |
| `--ei fps 120` | Optional sleep-based engine cap; default 0 is uncapped; this cap missed display deadlines in testing |
| `--ef scale 0.5` | Half internal width/height; default 1.0 is full native resolution |
| `--ei images 3` | Requested swapchain image count, clamped 2–4; driver actual count can differ |
| `--ei refresh 0` | Disable the window/surface rate request for comparison |
| `--ei msaa 0/1/2` | Off/2x/4x; default remains 4x |
| `--ez reverseLandscape true` | Request reverse landscape; this OPPO ignored the request and retained rotation 90 |
| `--ez validation true` | Require the packaged Khronos validation layer and enable synchronization validation |

Use one change per comparison. Distinguish engine FPS, unique displayed frames, and the hardware refresh rate. To read presentation timestamps independently, see `../Tools/RuneValidation/README.md`.

For development validation, optionally pass `--validation-layer /path/to/arm64-v8a/libVkLayer_khronos_validation.so` to the APK packager. The tested layer is Khronos 1.4.363.0, downloaded from its official release and hash-checked. Omit that option for the release APK; no global Android debug-layer setting is needed.

## Desktop regressions

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=RelWithDebInfo
cmake --build build --target SurrealEngine -j6
build/SurrealEngine.app/Contents/MacOS/SurrealEngine \
  --rune-probe --probe-map=SailingShip.run /absolute/path/to/RuneClassic
```

On Linux the executable is `build/SurrealEngine`. The same diagnostic flags (`--direct`, `--close-menu`, `--url`, `--maxframes`, `--capture-frame`, `--probe-forward-frames`, `--probe-fire-frame`, `--probe-target`, `--trace-rune-combat`, `--profile-frames`, `--render-msaa`, `--render-vsync`, `--render-overlap`, `--render-mailbox`, `--maxfps`, `--probe-seed`, `--vulkan-validation`) can be passed directly to the desktop executable. Headless native Android probes additionally need the native shared libraries and PK3 together under `/data/local/tmp`, appropriate `LD_LIBRARY_PATH`, and root access when reading DroidDeck's private original asset directory; use retained `android-device-probe.log` unless new changes require another run.

### Upscaler and pacing diagnostics

`--ez upscale true` selects GSR at 75% dimensions; `false` selects Native. `--ei pacing 0` restores the old uncapped presentation path for comparisons. Pacing defaults to 1. Both flags are Activity launch extras. Do not combine pacing with the legacy `fps` sleep-cap extra. The UI reports battery temperature and engine FPS; use `Tools/RuneValidation/android_present.py` for actual presentation intervals.


### Enemy combat arena

Tap **New fight** at the top left to start or retry one goblin encounter. This reloads DM-Hildir with a fresh Ragnar and grants a Viking shield before the goblin spawns. Attack uses the hand axe; hold Block to raise the shield. Protection ends when the shield breaks. New fight discards the current arena encounter, not a saved campaign. The screen stays awake while the game is visible.

The same package/signing key and OPPO refresh entry are retained. No new refresh exception is required for this update.

Bounded diagnostic examples (with the app installed and game assets already imported):

```sh
python3 Tools/RuneValidation/android_combat.py --device "$RUNE_DEVICE" \
  --case attack --output /absolute/path/to/analysis/combat-attack
python3 Tools/RuneValidation/android_combat.py --device "$RUNE_DEVICE" \
  --case block --output /absolute/path/to/analysis/combat-block
```

Run one device test at a time. Other cases: `unblocked`, `reach`, `stool-control`, `stool-attack`. Logs, JSON results and a screenshot when fighting begins are saved beside the output prefix. These are frame-based gameplay fixtures, not fixed-time performance benchmarks. Real-time timing can change the outcome of the repeated-attack case.

Activity extras: `--es enemy GoblinWarrior`, `--ei enemyFrame 240`, `--es shield VikingShield`, `--ei fire 60`, `--ei fireHold 8`, `--ei fireRepeat 60`, `--ei block 200`, `--ei blockHold 1600`, `--ez checkReach true`. Shield grant occurs at frame 120; default enemy spawn is frame 30. Reachability assertions need an unobstructed seed-1 arena fixture. Corresponding native flags are `--probe-enemy`, `--probe-enemy-frame`, `--probe-shield`, `--probe-fire-frame`, `--probe-fire-hold`, `--probe-fire-repeat`, `--probe-block-frame`, `--probe-block-hold`, `--probe-check-reach`.

See `../Docs/RunePort/COMBAT.md` for exact results and remaining gaps.

### Camera, campaign and wider combat

Ragnar and carried equipment now follow the original near-camera fade request.
`--ei cameraFade 0` disables it for diagnostics; default is 1. `--ez cameraProbe true`
logs camera distance, fade, map, player state and physics without changing them.
The Vulkan frame-capture path uses RGBA and the internal render dimensions; use an
Android screenshot to inspect the final GSR presentation and native overlays.

**Use** picks up a landed weapon through the original use/animation path. **Throw**
uses the original throw input. **Campaign / saves** offers the original Medium
campaign opening, quick save (slot 9), quick load and checkpoint load (slot 10).
Saving follows the original guards: alive, single-player, outside scripted or
uninterrupted states. Loading/new campaign asks before discarding the current
unsaved session. Native UI requests are queued and consumed between game frames.

For reproducible tests without altering normal save slots:

```sh
python3 Tools/RuneValidation/android_campaign.py --device "$RUNE_DEVICE" \
  --output /absolute/path/to/analysis/campaign --cases save-flow save-resume
python3 Tools/RuneValidation/android_campaign.py --device "$RUNE_DEVICE" \
  --output /absolute/path/to/analysis/campaign --cases limb-head limb-left limb-right throw drop dark-viking
python3 Tools/RuneValidation/android_stage_fps.py --device "$RUNE_DEVICE" \
  --stage combat --output /absolute/path/to/analysis/fps-combat-native
```

Other FPS stages: `village`, `underwater`, `transitions`. Native resolution is the
default. Combat replenishes health/durability only in the opt-in endurance fixture
so the sample stays active; it is a synthetic workload. The user prioritizes FPS
across stages, not extended heat comparisons. These tools do not change refresh
policy and leave the game visible after a presentation measurement.

`--es saveTest NAME` puts fixture saves and `.mapname` metadata in the app's
`files/validation-saves/NAME`. The equivalent native option is
`--save-directory=/absolute/path`. `--ez saveFlow true` exercises repeated saves,
a moving-state roundtrip and two original exits; `--ei resumeSlot 90` checks a fresh
process resume. `--es weaponProbe throw/drop`, `--ei limbJoint 9/15/20`, and
`--ez endurance true` are opt-in fixtures. Do not enable fixtures during normal play.

Read `../Docs/RunePort/CAMPAIGN.md` for tested coverage and remaining limits.

### Use button pickup

Stand near the item, stop moving and tap **Use** after the current animation finishes. The Android Left Control event now falls back to Rune's legacy Ctrl binding when Left Control is unassigned; Block's separate Right Control binding is preserved. Food follows the original health rules. The end-to-end regression is `Tools/RuneValidation/android_touch_pickup.py`; it taps real Android buttons and checks both axe recovery and food consumption.

### Renderer recovery and diagnostics

Android gameplay omits the unused Vulkan selection output by default; actual
selection frames retain their original path. Native resolution and 4x MSAA are
unchanged. HOME/resume now recreates a lost Android surface without restarting
the game; three validation-enabled cycles passed. Read RENDERER-FIXES.md under
Docs/RunePort for evidence, performance caveats and fixture instructions.
`--ei omitHit 0` restores the original output for diagnostics. In-pass color
resolve (`--ei inpassResolve 1`) and unused-store discard (`--ei discardHit 1`)
remain opt-in experiments. All three options require a fresh Activity launch.
