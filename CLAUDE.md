# Rune Classic Android handoff

Updated October 24, 2026. Read this before continuing. The user wants a native Android version of Rune Classic and needs another agent to continue when Codex usage runs out.

## Current outcome

This is a SurrealEngine adaptation, not decompilation into a complete original C++ source project. It uses Rune's original packages, compiled UnrealScript, textures, sounds, maps and models. The new engine is native ARM64 Android code. It uses SDL2 and Vulkan, without Wine, Box64 or PC emulation.

A signed prototype APK is installed as **Rune Classic Prototype**, package `org.runeclassic.port`, on rooted **OPPO Pad Mini OPD2515**, Adreno 829. Its files are independent of DroidDeck. Normal icon launch starts DM-Hildir with a hand axe and no frame limit. Tap **New fight** (top left) to reload this arena with a fresh player, Viking shield and one GoblinWarrior. The button also retries after death; it does not save a campaign.

Verified:

- Real GoblinWarrior encounter on Android: original AI acquires/chases/attacks; normal attack input kills it (70→40→10→-20 health), with Ragnar surviving at 60 health. Raised Viking shield protects at 100 health while durability falls 70→7 and breaks; further hits damage/kill Ragnar. Lowered-shield control reaches the Dying state. Read `Docs/RunePort/COMBAT.md` for fixtures, native recovery and limits.

- Native Android headless probe parses Ragnar: 25 mesh variants, 38 joints, 612 sequences, 15,594 frame entries, and SailingShip: 1,904 actors.
- Vulkan rendering on the device: textured world, animated Ragnar and HUD; captured frame inspected.
- VillageRuin enters PlayerWalking and moves about 470 horizontal units with normal W input in a bounded test.
- DM-Hildir gives a hand axe through original game startup. A spawned stool survives the no-attack control and is destroyed after attack input. These tests pass on desktop and Android. The stool uses capsule collision fallback, so enemy joint-hit masks and dismemberment are unverified.
- On-screen Attack registers the same stool hit; before/after screen captures show removal. Movement button and right-side drag look visibly change player/view position. Jump/menu buttons and simultaneous multi-touch are not validated. The Block button is now tested with an equipped shield; see the combat evidence.
- Original DroidDeck configuration/save hashes matched before/after initial device tests.
- Android app relaunch originally failed due to process-global native registrations. The Activity now calls its superclass destruction (which joins the SDL engine thread), then kills only its own process. Multiple launches passed afterward. This is a prototype lifecycle workaround.
- Android display now fills the 2520x1680 landscape surface with upright world/HUD/controls. The renderer pre-rotates its final image into the native swapchain orientation. Actual 90-degree transform is verified; forcing reverse landscape was ignored by this firmware, so the 270-degree branch remains unverified.
- Native-resolution performance improved through corrected BSP span merging, cached class-property lookup, CPU/GPU overlap and mailbox presentation. Short uncapped engine runs reached 164.8 and 165.5 FPS with 4x MSAA. Independently measured presentation reached 120.05 FPS after applying the Rune-only OPPO refresh rule. See `Docs/RunePort/PERFORMANCE.md` for the final release measurement and limitations.
- Original 60-69 FPS results used a broken 1024x768 drawable and are not comparable to native-resolution results.
- Vulkan core and synchronization validation completed 1800-frame runs without reported graphics warnings/errors after fixing the unsupported composite-alpha setting. Android and desktop headless probes pass, plus the 100000-operation BSP coverage oracle and sanitizer checks.
- Stool control survives and attack destroys it with the new renderer. On-screen attack, movement and drag-look were checked again with screenshots.
- Latest desktop build and headless SailingShip regression pass.

## Latest user decision and next work

The user requested subtle bloom/color tuning, then a quality upscaler and proper 120 FPS pacing with live comparison. Both are implemented. The first top-right button switches Original/Enhanced; the second switches Native/75% Snapdragon GSR v1. Both persist. The overlay shows engine FPS, target FPS and battery temperature. Read `Docs/RunePort/UPSCALING.md` for the current implementation, measured presentation/thermal results, and validation. `VISUAL-COMPARISON.md` is the previous uncapped release and remains historical evidence. The game HUD is still part of the lower-resolution scene; Android controls are native. The user then asked to continue enemy combat autonomously; the first goblin encounter is now validated. Campaign save/load and transitions are next.

The user prioritized low FPS and expected 120 FPS. There were two separate bottlenecks: synchronous rendering/presentation and an OPPO hardware refresh restriction. Android reported 120 Hz and no UID override while SurfaceFlinger presentation timestamps and the SDM hardware dump showed 60 Hz. The earlier conclusion that a refresh exception was unnecessary was incorrect.

The existing OppoPilot/Refresh Manager mechanism now holds **only Rune** at 120 Hz: `persist.opdrr.42800e61=3`, applied through `oplusscreenmode` transaction 12 for `org.runeclassic.port`. The property was previously absent/empty. Other refresh properties were compared and unchanged. Original DroidDeck configuration hashes also match. No global refresh, GPU clocks, audio, Wi-Fi or firmware settings were changed. The hook was already installed; no reboot was needed.

Current Android defaults: saved Native/75% GSR quality (Native initially), 4x MSAA, CPU/GPU overlap, AndroidX Swappy 2.1.3 targeting 120 FPS, mailbox presentation when supported, and 120 Hz window/surface requests. Android UI Views request the high refresh category. The manifest identifies the same package as a game; UID 10300, signing identity and Rune's existing refresh entry were preserved. A paced-mailbox short control measured 119.993 displayed FPS with an 8.334 ms p95. Do not infer sustained performance from this alone; the longer results and limitations are in UPSCALING.md. Native measured 119.870 displayed FPS over 185 seconds, and GSR measured 119.878 then 119.891 FPS in consecutive three-minute samples. Native battery rose 38.0→39.5°C; GSR stayed near 38°C over more than six minutes, but its starting PhoneTemp was cooler, so heat savings remain preliminary. `--ei pacing 0` remains an uncapped control, and `--ei mailbox 0` selects FIFO while pacing is on. Do not combine the old sleep-based `fps` cap with Swappy.

Swappy integration details matter: configure auto interval mode *after* initialization; calling before init is a no-op. Its internal semaphore reuse failed modern synchronization validation, so a function-provider presentation bridge consumes its semaphore on the queue and supplies WSI with a per-image semaphore. Preserve this fix and validate swapchain changes. A FIFO+Swappy experiment underperformed on this OPPO even though uncapped FIFO reached 120; mailbox+Swappy is the selected path.

Next work:

1. Extend beyond the validated goblin encounter: additional enemy classes, limb severing, thrown weapons and collision parity. Do not infer full combat compatibility from one enemy.
2. Validate save/load and level transitions while preserving saves; exercise renderer cache flush/reallocation across transitions.
3. Measure more maps, active combat and longer thermal behavior. Extend the upscaler/pacing comparison to active combat, sustained sessions and cooling-normalized repetitions.
4. Verify the opposite physical landscape orientation and more lifecycle cases. Background/resume and repeated quality/effects switching passed the upscaler validation checks. A reverse-orientation intent alone did not rotate this OPPO, so do not claim both orientations are validated.

## Important remaining limitations

- Full campaign compatibility is not established; one goblin encounter is validated. Offline stat/achievement callbacks are functional **session-only** counters; they do not persist or sync with Steam.
- Joint force/IK natives such as ApplyJointForce and GetJointRot still need work. Missing natives should fail by name and script stack; implement from evidence rather than silently stubbing.
- AnimProxy upper-body pose currently selects integer frames; fractional proxy interpolation, tween continuity and dynamic joint physics remain incomplete. Apparent animation stutter may differ from engine FPS.
- SweepActors is an initial implementation: animated flagged joint boxes, capsule fallback, world occlusion, low/high hit masks and sample cap. Exact native sample/end-point behavior, collision parity and dismemberment remain unverified.
- Attachment following and detachment pass transform probes, but original scale/orientation and dropped/thrown weapon parity are not proven.
- Audio initializes, but audible output has not been independently verified.
- Interruptions, controllers, jump/menu and multi-touch need tests. Raised-shield combat and the Block touch button are verified; a bare hand has no shield protection.
- Measured 120 FPS presentation covers the documented DM-Hildir tests, not the full campaign or a long thermal soak. End-to-end input latency is unmeasured.

## Source map

- `SurrealEngine/Packages/Engine/Resources/Mesh/USkelModel.*`: Rune resource parser, compressed animation reader, CPU skinning, layered pose and attachment transforms.
- `SurrealEngine/Native/NRune.*`: Rune native bindings, joint queries/look, attach/detach, FrameSweep/SweepActors (including carried shields), ballistic CalcArcVelocity and offline session stats.
- `SurrealEngine/Packages/Engine/Actors/Pawn/UPawn_ReachWalking.cpp`: blocking goal contact counts as reachable; obstacle and vertical checks remain.
- `SurrealEngine/RuneCombat.h`: atomic UI request for a fresh arena; Engine.cpp consumes it between frames.
- `SurrealEngine/Packages/Engine/Actors/UActor_Animation.cpp`: proxy mesh resolution and FrameNotify dispatch.
- `SurrealEngine/Packages/Engine/Actors/UActor.cpp`: attachment updates after physics.
- `SurrealEngine/Render/VisibleMesh.cpp`, `VisibleActor.cpp`, actor render bounds: Rune display mesh/transforms.
- `SurrealEngine/GameApp.cpp`: headless regression suite, direct launch.
- `SurrealEngine/Engine.cpp`: bounded frame capture, movement/attack/target probes and benchmark timing.
- `SurrealEngine/Render/RenderSubsystem.cpp`: opt-in broad renderer timing.
- `SurrealEngine/RenderDevice/Vulkan/CommandBufferManager.*`: one pending GPU submission, retained command/resource lifetimes, CPU/GPU timing and safe completion before shared descriptor updates.
- `SurrealEngine/RenderDevice/Vulkan/VulkanRenderDevice.*`: alternate vertex/index/upload buffers, presentation pre-rotation and explicit waits before cache/resource destruction.
- `SurrealEngine/RenderDevice/RenderDevice.cpp`: render-scale and MSAA/vsync diagnostics.
- `Tools/RuneValidation/`: BSP coverage oracle and Android presentation-timestamp reader.
- `Android/MainActivity.java`: SDL Activity, asset preparation, touch overlay, persistent quality/effects toggles, battery/FPS display, per-app refresh requests and lifecycle workaround.
- `SurrealGPU/src/androidframepacing.*`: Swappy extension/lifecycle integration and per-image presentation semaphore bridge. `Android/FramePacing.cmake` pins the official library.
- `Thirdparty/sgsr/`: licensed spatial upscaler source and presentation-shader adaptation.
- `Android/MainAndroid.cpp`: SDL_main, private log and resource/config paths.
- `Android/build_apk.py`: manual SDK/JDK packaging and local debug signing; no Gradle required.
- CMake/SurrealWidgets changes: Android SDL2 backend, resource/fonts/file/error portability and shared entry library.

Other compatibility changes include UTF-16 INI loading, case-insensitive package extensions, grouped DynamicLoadObject texture lookup, VM struct temporary initialization and struct-array loading, Rune decal return signature, Canvas lines and Rune TraceTexture index/signature.

## Build, deploy and test

See `Android/README.md` for commands. The repo includes engine dependencies already tracked by upstream, but SDL2 is fetched separately at the pinned commit and Android configure downloads the hash-pinned official Swappy AAR. No game download is provided.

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

Latest performance/validation evidence is listed in `Docs/RunePort/PERFORMANCE.md`. Historical logs below cover earlier milestones:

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
