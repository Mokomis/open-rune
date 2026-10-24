# Rune Classic Android handoff

Updated October 24, 2026. Read this before continuing. The user wants a native Android version of Rune Classic and needs another agent to continue when Codex usage runs out.

## Current outcome

This is a SurrealEngine adaptation, not decompilation into a complete original C++ source project. It uses Rune's original packages, compiled UnrealScript, textures, sounds, maps and models. The new engine is native ARM64 Android code. It uses SDL2 and Vulkan, without Wine, Box64 or PC emulation.

A signed prototype APK is installed as **Rune Classic Prototype**, package `org.runeclassic.port`, on rooted **OPPO Pad Mini OPD2515**, Adreno 829. Its files are independent of DroidDeck. Normal icon launch starts DM-Hildir with a hand axe and no frame limit.

Verified:

- Native Android headless probe parses Ragnar: 25 mesh variants, 38 joints, 612 sequences, 15,594 frame entries, and SailingShip: 1,904 actors.
- Vulkan rendering on the device: textured world, animated Ragnar and HUD; captured frame inspected.
- VillageRuin enters PlayerWalking and moves about 470 horizontal units with normal W input in a bounded test.
- DM-Hildir gives a hand axe through original game startup. A spawned stool survives the no-attack control and is destroyed after attack input. These tests pass on desktop and Android. The stool uses capsule collision fallback, so enemy joint-hit masks and dismemberment are unverified.
- On-screen Attack registers the same stool hit; before/after screen captures show removal. Movement button and right-side drag look visibly change player/view position. Jump/block/menu buttons exist but are not individually validated; simultaneous multi-touch is not validated.
- Original DroidDeck configuration/save hashes matched before/after initial device tests.
- Android app relaunch originally failed due to process-global native registrations. The Activity now calls its superclass destruction (which joins the SDL engine thread), then kills only its own process. Multiple launches passed afterward. This is a prototype lifecycle workaround.
- Short Android walking benchmark: existing refresh behavior 60.05 FPS and repeat 60.00 FPS; per-app 120 Hz request 68.31 FPS and final installed default 68.79 FPS. 4x MSAA stays enabled; disabling it barely helped (69.14 FPS). These are engine wall-clock samples, not independently counted displayed frames.
- Latest desktop build and headless SailingShip regression pass.

## Latest user decision and next work

The user asked whether OPPO's refresh exception program was needed. Live inspection showed Rune has no `persist.opdrr.42800e61` rule, but its window and native surface request 120 Hz, the active display mode is 120 Hz, and Android reports no UID frame-rate override. OPPO logs revised its initial launch rate to 120 Hz. No refresh exception or global display setting was changed. Avoid treating panel refresh as game FPS.

The recommended order, before this GitHub handoff request, was:

1. Fix Android display sizing/orientation. Portrait device captures show landscape game/controls at the top and unused black space below; earlier captures also showed a stretched portrait layout. Do not claim this is fixed merely because the manifest requests landscape. Native offscreen capture is 1024x768; the panel is 1680x2520/2520x1680. Investigate SDL drawable size, Android surface transform and swapchain extent with live evidence.
2. Profile rendering/frame pacing and animation smoothness while moving/fighting. Current benchmark averages about 2 ms game tick and 12.5 ms rendering including submission/presentation waits. Do not call this proven GPU saturation. CPU scene work, CPU skinning/repeated skeleton decoding, synchronization and presentation are candidates to measure.
3. Validate one real enemy encounter: damage, blocking, death, joint collisions and required native interfaces.
4. Validate save/load and level transitions while preserving existing saves.

## Important remaining limitations

- Full campaign and enemy encounter compatibility is not established.
- Joint force/IK natives such as ApplyJointForce and GetJointRot still need work. Missing natives should fail by name and script stack; implement from evidence rather than silently stubbing.
- AnimProxy upper-body pose currently selects integer frames; fractional proxy interpolation, tween continuity and dynamic joint physics remain incomplete. Apparent animation stutter may differ from engine FPS.
- SweepActors is an initial implementation: animated flagged joint boxes, capsule fallback, world occlusion, low/high hit masks and sample cap. Exact native sample/end-point behavior, collision parity and dismemberment remain unverified.
- Attachment following and detachment pass transform probes, but original scale/orientation and dropped/thrown weapon parity are not proven.
- Audio initializes, but audible output has not been independently verified.
- Background/resume, interruptions, controllers, jump/block/menu and multi-touch need tests.
- No sustained 120 FPS or latency claim is supported.

## Source map

- `SurrealEngine/Packages/Engine/Resources/Mesh/USkelModel.*`: Rune resource parser, compressed animation reader, CPU skinning, layered pose and attachment transforms.
- `SurrealEngine/Native/NRune.*`: Rune native bindings, joint queries/look, attach/detach, FrameSweep and SweepActors.
- `SurrealEngine/Packages/Engine/Actors/UActor_Animation.cpp`: proxy mesh resolution and FrameNotify dispatch.
- `SurrealEngine/Packages/Engine/Actors/UActor.cpp`: attachment updates after physics.
- `SurrealEngine/Render/VisibleMesh.cpp`, `VisibleActor.cpp`, actor render bounds: Rune display mesh/transforms.
- `SurrealEngine/GameApp.cpp`: headless regression suite, direct launch.
- `SurrealEngine/Engine.cpp`: bounded frame capture, movement/attack/target probes and benchmark timing.
- `SurrealEngine/Render/RenderSubsystem.cpp`: opt-in broad renderer timing.
- `SurrealEngine/RenderDevice/RenderDevice.cpp`: diagnostic MSAA/vsync overrides.
- `Android/MainActivity.java`: SDL Activity, asset preparation, basic touch overlay, launch arguments, per-app 120 Hz request and lifecycle workaround.
- `Android/MainAndroid.cpp`: SDL_main, private log and resource/config paths.
- `Android/build_apk.py`: manual SDK/JDK packaging and local debug signing; no Gradle required.
- CMake/SurrealWidgets changes: Android SDL2 backend, resource/fonts/file/error portability and shared entry library.

Other compatibility changes include UTF-16 INI loading, case-insensitive package extensions, grouped DynamicLoadObject texture lookup, VM struct temporary initialization and struct-array loading, Rune decal return signature, Canvas lines and Rune TraceTexture index/signature.

## Build, deploy and test

See `Android/README.md` for commands. The repo includes engine dependencies already tracked by upstream, but SDL2 is fetched separately at the pinned commit. No game download is provided.

Local continuation workspace (same Mac): `/Users/rwillmore/Documents/Codex/2026-10-23/rune`.

- Engine checkout: `work/SurrealEngine`.
- Local game copy: `work/rune-classic` (System, Meshes, Maps, Textures, Sounds, Music).
- SDL2 checkout: `work/SDL2`.
- Build dirs: `work/SurrealEngine/build` and `build-android`.
- NDK: `/opt/homebrew/share/android-commandlinetools/ndk/27.0.12077973`.
- SDK: `/opt/homebrew/share/android-commandlinetools`.
- JDK: `/opt/homebrew/opt/openjdk@21`.
- Device USB serial: `99cc517a`. Wireless was `192.168.68.51:37547`; rediscover if stale.
- Prototype assets: `/data/user/0/org.runeclassic.port/files/game`.
- Prototype log: `/data/user/0/org.runeclassic.port/files/native-run.log`.
- Original installation: `/data/user/0/com.droiddeck.launcher/files/linuxfs/root/.local/share/Steam/steamapps/common/Rune Classic`.

The APK signing key remains local at `build-android/apk/debug.keystore` and is deliberately excluded from GitHub. A fresh build elsewhere generates a different key and cannot update the installed APK using `install -r`. Preserve app data and use the existing key for same-device updates. Do not uninstall the app to work around this without backing up its private data and discussing that step with the user.

## Evidence and recovered scripts

`Docs/RunePort/INVESTIGATION.md` is the longer chronological investigation. Its later sections supersede earlier intermediate milestones. `Docs/RunePort/evidence/` contains retained native pseudocode, REA evidence JSON, package inventories, model/native probes, build/runtime logs and before/after configuration hashes. Failed intermediate logs are retained intentionally; use the final/control logs to assess validated behavior.

Useful current logs:

- `android-device-probe.log`, `android-render-first.log`, `android-walking.log`.
- `android-combat-control.log`, `android-combat-attack.log`, `android-touch-attack.log`.
- `android-fps-walking-baseline.log`, `android-fps-baseline-repeat.log`, `android-fps-refresh120.log`, `android-fps-final.log`.
- `probe-desktop-profile.log`, `probe-desktop-final.log`.

Recovered script text lives in `Tools/RuneRecovery/recovered-scripts/`: 3,015 embedded TextBuffers, 1,265 unique contents, including compatibility-package duplicates. Original defaults remain in compiled package data; recovered text alone is not a rebuildable game project and has not been fully matched to bytecode.

Native pseudocode was obtained with REA and existing Ghidra 12.1.4/Java 21. Evidence IDs and hashes are in the report and retained JSON. Pseudocode is not original compilable source. Recovery scripts use pinned `rea-agents@6.3.0` and a temporary stdio server; they do not edit agent integration configuration.

## Working constraints

Preserve original DroidDeck installation, saves, Punktfunk and OppoPilot settings. Use only the separate prototype for experiments. Prefer per-app changes; do not modify global refresh/root/firmware settings based on guesses. Keep snapshot/rollback/readback for device policy experiments. No reboot/flash/OTA is part of this task.

Keep this repository private and preserve third-party licenses. Do not push AI-authored changes to SurrealEngine upstream; its NO-AI rule requests a separate fork. Do not force-push or commit signing keys, original game assets, local SDKs/toolchains or build outputs. The private release contains the development APK and investigation artifacts.

When reporting progress, distinguish source support, headless probes, actual Android rendered behavior and unverified gameplay. The original game's campaign is not complete merely because a map renders.
