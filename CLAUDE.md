# Rune Classic Android handoff

Updated October 24, 2026. Read this before continuing. The user wants a native Android version of Rune Classic and needs another agent to continue when Codex usage runs out.

## Latest playability checkpoint

Latest requested additions: [WORLD-FEATURES.md](Docs/RunePort/WORLD-FEATURES.md).
Environmental audio, optional headphone HRTF, generated normal relief and optional
parallax are available under Clarity → World detail / sound. All new integration
and shaders are our own code; no mod code or mod assets were imported. Existing
OpenAL handles the audio DSP. Maps are generated in memory from the user's game
textures, limited to static Wood/Rock/Brckston surfaces. The ledger records
provenance, comparison controls, performance, evidence and limitations. Parallax
showed a material cost in DeepUnder3 and should remain optional/off. Continue
campaign work with native4x FPS checks; these effects do not establish full
campaign parity or sustained120FPS.

Latest fix: [CAMERA-OCCLUSION.md](Docs/RunePort/CAMERA-OCCLUSION.md). Close-camera
fading now preserves surface depth, hides the body when the camera enters it,
and respects hidden attachment parents. Actual wall movement and native4x GPU
checks pass; a short displayed sample measured119.80FPS. The INI save crash on
bracketed metadata is also fixed; isolated save/load and ARM regressions pass.
Normal saves/preferences are preserved. v0.7.2-camera-fix supersedes the earlier
visual release below. The user's current saved clarity is Medium/16x/Medium,
with Enhanced and upscaling enabled; native4x tests use intent overrides.

Latest visual addition: [CLARITY.md](Docs/RunePort/CLARITY.md). Android now defaults
to Low adaptive sharpening, 16x texture filtering and Low shadow/midtone lift,
with independent controls and an Original comparison in the Clarity menu. These
are separate from bloom/color and preserve native resolution / 4x MSAA. Native
GPU pixel and synchronization checks pass. See the clarity ledger for device
comparison results and the installed build; v0.7.0 below is the earlier release.

Read [PLAYABILITY.md](Docs/RunePort/PLAYABILITY.md). Ordinary Rune skeletons now
use the original world-space PositionOffset; this fixes displaced dwarf mech
geometry and restores damage in both directions. Mech, SnowBeast and goblin
encounters, real touch weapon/food pickup, rope release and isolated save/load
regressions pass. Desktop/ARM placement and mechanics fixtures pass. Short
native4x encounter samples measured119.97FPS, including death/idle states.
SailingShip naturally reaches SinkingShip and releases the player to swimming;
the next exit is still unverified. Twenty-four later map entries through Asgard
load without script exceptions; most short samples were117–120FPS, with the
waterwheel entry104.09FPS and DwarfMap2 at115.11FPS. TrialPit/THORmap5B longer
opening checks return player control. Full campaign traversal remains incomplete.
Rune also now accepts nearby pawn targets using the original melee-reach rule,
with desktop/ARM VM tests preserving wall/pain/water/distance guards. Further
reachability differences and visual warnings remain documented in PLAYABILITY.md.

## Campaign expansion checkpoint (October 24)

The current source adds original Polyobj rendering/collision/keyed motion, camera
path/event corrections, WaitForRelease/Release, waterline queries, effects-only
StopAllSound, nearest navigation lookup, canvas projection, and native particle/
beam rendering and lifecycle. HelLift falling and brush-surface crashes are fixed.
Read [CAMPAIGN-EXPANSION.md](Docs/RunePort/CAMPAIGN-EXPANSION.md),
[PARTICLES.md](Docs/RunePort/PARTICLES.md), [CAMPAIGN-GAPS.md](Docs/RunePort/CAMPAIGN-GAPS.md)
and [CAMPAIGN-ROUTE.md](Docs/RunePort/CAMPAIGN-ROUTE.md) before continuing.

Desktop and ARM headless fixtures pass. The corrected opening naturally reaches
RagnarVillage2 and restores player control; DeepUnder3 original vine climbing,
stopping and jumping off pass at 60/120 simulation steps. Save/load and original
SinkingShip2 → DeepUnder1Odin → DeepUnder3 exit fixtures still pass. These are bounded
checks, not a complete campaign traversal. HelLift has no suitable clear interval
for the current rope fixture, so that rope case is not validated.

**Latest priority: get the game working.** Further graphics/heat tuning is deferred.
The renderer now omits its unused selection output on Android, fixes dynamic
viewport restoration and depth barriers, and recovers a lost Android Vulkan
surface after HOME/resume. Three resume cycles and native 4x pixel/hit/bloom
validation pass. Read [RENDERER-FIXES.md](Docs/RunePort/RENDERER-FIXES.md).
Short optimized samples reached118FPS, but a longer sample fell to101.59FPS as
available GPU clocks changed. This does not establish sustained120FPS or a
controlled speedup. In-pass resolve and store-discard experiments default off.
Continue campaign progression, enemy mechanics and blockers with native4x checks.

No new game assets or saves belong in Git. [v0.7.0-playability](https://github.com/Mokomis/rune-classic-android/releases/tag/v0.7.0-playability)
is published as a private prerelease, with the installed APK and checksum. Its
source target is `9ae1180b96f0363c0f542eb8533e5b7c2fa9860f`; the package and local
signing key are preserved. GitHub's uploaded-asset digest matches the installed
APK. See `Docs/RunePort/evidence/playability/installed-build.json`.
The tablet is left in a normal icon-launch session, outside isolated test saves.
Latest playability logs are under `Docs/RunePort/evidence/playability/`.

## Current outcome

This is a SurrealEngine adaptation, not decompilation into a complete original C++ source project. It uses Rune's original packages, compiled UnrealScript, textures, sounds, maps and models. The new engine is native ARM64 Android code. It uses SDL2 and Vulkan, without Wine, Box64 or PC emulation.

A signed prototype APK is installed as **Rune Classic Prototype**, package `org.runeclassic.port`, on rooted **OPPO Pad Mini OPD2515**, Adreno 829. Its files are independent of DroidDeck. Normal icon launch starts DM-Hildir with a hand axe and no frame limit. Tap **New fight** (top left) to reload this arena with a fresh player, Viking shield and one GoblinWarrior. The button also retries after death. **Campaign / saves** starts the original Medium campaign or saves/loads quick slot 9 and checkpoint 10. **Use** and **Throw** are now exposed on touch controls. New campaign/load warns before replacing unsaved progress.

Verified:

- Real GoblinWarrior encounter on Android: original AI acquires/chases/attacks; normal attack input kills it (70→40→10→-20 health), with Ragnar surviving at 60 health. Raised Viking shield protects at 100 health while durability falls 70→7 and breaks; further hits damage/kill Ragnar. Lowered-shield control reaches the Dying state. Read `Docs/RunePort/COMBAT.md` for fixtures, native recovery and limits.

- Native Android headless probe parses Ragnar: 25 mesh variants, 38 joints, 612 sequences, 15,594 frame entries, and SailingShip: 1,904 actors.
- Vulkan rendering on the device: textured world, animated Ragnar and HUD; captured frame inspected.
- VillageRuin enters PlayerWalking and moves about 470 horizontal units with normal W input in a bounded test.
- DM-Hildir gives a hand axe through original game startup. A spawned stool survives the no-attack control and is destroyed after attack input. These tests pass on desktop and Android. The stool uses capsule collision fallback. New direct-script severing fixtures pass; natural melee joint-mask parity remains unverified.
- On-screen Attack registers the same stool hit; before/after screen captures show removal. Movement button and right-side drag look visibly change player/view position. Jump/menu buttons and simultaneous multi-touch are not validated. The Block button is now tested with an equipped shield; see the combat evidence.
- Original DroidDeck configuration/save hashes matched before/after initial device tests.
- Android app relaunch originally failed due to process-global native registrations. The Activity now calls its superclass destruction (which joins the SDL engine thread), then kills only its own process. Multiple launches passed afterward. This is a prototype lifecycle workaround.
- Android display now fills the 2520x1680 landscape surface with upright world/HUD/controls. The renderer pre-rotates its final image into the native swapchain orientation. Actual 90-degree transform is verified; forcing reverse landscape was ignored by this firmware, so the 270-degree branch remains unverified.
- Native-resolution performance improved through corrected BSP span merging, cached class-property lookup, CPU/GPU overlap and mailbox presentation. Short uncapped engine runs reached 164.8 and 165.5 FPS with 4x MSAA. Independently measured presentation reached 120.05 FPS after applying the Rune-only OPPO refresh rule. See `Docs/RunePort/PERFORMANCE.md` for the final release measurement and limitations.
- Original 60-69 FPS results used a broken 1024x768 drawable and are not comparable to native-resolution results.
- Vulkan core and synchronization validation completed 1800-frame runs without reported graphics warnings/errors after fixing the unsupported composite-alpha setting. Android and desktop headless probes pass, plus the 100000-operation BSP coverage oracle and sanitizer checks.
- Stool control survives and attack destroys it with the new renderer. On-screen attack, movement and drag-look were checked again with screenshots.
- Latest desktop build and headless SailingShip regression pass.

## Touch pickup correction

The user found that Use could not pick up weapons/items. SDL emits LControl, but Rune binds Ctrl=Use and leaves LControl empty. Rune now falls back to Ctrl only for an unbound LControl; Right Control/Block and explicit assignments are preserved. Earlier weapon fixtures injected Ctrl directly and missed the Android mismatch. Read `Docs/RunePort/TOUCH-PICKUP.md`; Android interaction checks must tap actual UI buttons.

## Latest user decision and next work

The user requested subtle bloom/color tuning, then a quality upscaler and proper 120 FPS pacing with live comparison. Both are implemented. The first top-right button switches Original/Enhanced; the second switches Native/75% Snapdragon GSR v1. Both persist. The overlay shows engine FPS, target FPS and battery temperature. Read `Docs/RunePort/UPSCALING.md` for the current implementation, measured presentation/thermal results, and validation. `VISUAL-COMPARISON.md` is the previous uncapped release and remains historical evidence. The game HUD is still part of the lower-resolution scene; Android controls are native. The user then asked to continue enemy combat autonomously; the first goblin encounter is now validated. Camera crowding, wider combat, save/load and transitions are now implemented and tested; read `Docs/RunePort/CAMPAIGN.md` and `DYNAMIC-JOINTS.md`. The latest user direction is to prioritize correct displayed FPS at every tested stage using native resolution only; extended heat and dual-resolution testing are not needed.

The user prioritized low FPS and expected 120 FPS. There were two separate bottlenecks: synchronous rendering/presentation and an OPPO hardware refresh restriction. Android reported 120 Hz and no UID override while SurfaceFlinger presentation timestamps and the SDM hardware dump showed 60 Hz. The earlier conclusion that a refresh exception was unnecessary was incorrect.

The existing OppoPilot/Refresh Manager mechanism now holds **only Rune** at 120 Hz: `persist.opdrr.42800e61=3`, applied through `oplusscreenmode` transaction 12 for `org.runeclassic.port`. The property was previously absent/empty. Other refresh properties were compared and unchanged. Original DroidDeck configuration hashes also match. No global refresh, GPU clocks, audio, Wi-Fi or firmware settings were changed. The hook was already installed; no reboot was needed.

Current Android defaults: saved Native/75% GSR quality (Native initially), 4x MSAA, CPU/GPU overlap, AndroidX Swappy 2.1.3 targeting 120 FPS, mailbox presentation when supported, and 120 Hz window/surface requests. Android UI Views request the high refresh category. The manifest identifies the same package as a game; UID 10300, signing identity and Rune's existing refresh entry were preserved. A paced-mailbox short control measured 119.993 displayed FPS with an 8.334 ms p95. Do not infer sustained performance from this alone; the longer results and limitations are in UPSCALING.md. Native measured 119.870 displayed FPS over 185 seconds, and GSR measured 119.878 then 119.891 FPS in consecutive three-minute samples. Native battery rose 38.0→39.5°C; GSR stayed near 38°C over more than six minutes, but its starting PhoneTemp was cooler, so heat savings remain preliminary. `--ei pacing 0` remains an uncapped control, and `--ei mailbox 0` selects FIFO while pacing is on. Do not combine the old sleep-based `fps` cap with Swappy.

Swappy integration details matter: configure auto interval mode *after* initialization; calling before init is a no-op. Its internal semaphore reuse failed modern synchronization validation, so a function-provider presentation bridge consumes its semaphore on the queue and supplies WSI with a per-image semaphore. Preserve this fix and validate swapchain changes. A FIFO+Swappy experiment underperformed on this OPPO even though uncapped FIFO reached 120; mailbox+Swappy is the selected path.

Next work:

1. Continue campaign compatibility beyond the tested opening and SinkingShip2 → DeepUnder1Odin → DeepUnder3 exits. These exits were invoked through original Touch scripts, not reached by a full playthrough.
2. Expand enemy and natural melee limb-hit coverage. Goblin direct limb-damage fixtures, thrown/dropped weapon recovery, and DarkViking damage in both directions pass; this does not establish exact collision parity.
3. Keep measuring actual displayed FPS when adding heavier scenes, enemies or effects. The user explicitly deprioritized heat testing. See CAMPAIGN.md for the latest stage measurements; do not extrapolate them to the entire game.
4. Fractional proxy interpolation/tween continuity, opposite landscape orientation, controllers and wider lifecycle coverage remain.

## Important remaining limitations

- Full campaign compatibility is not established; see CAMPAIGN.md for the tested enemy, save and transition subset. Offline stat/achievement callbacks are functional **session-only** counters; they do not persist or sync with Steam.
- GetJointRot and ApplyJointForce now work, with transient spring/accelerative skeleton dynamics validated numerically on desktop and ARM. Exact original physics parity, moving-platform collision and joint momentum continuity across save/load are not established. Other missing natives must fail by name/stack.
- AnimProxy upper-body pose currently selects integer frames; fractional proxy interpolation and tween continuity remain incomplete. Apparent animation stutter may differ from engine FPS.
- SweepActors is an initial implementation: animated flagged joint boxes, capsule fallback, world occlusion, low/high hit masks and sample cap. Exact native sample/end-point behavior and collision parity remain unverified. Direct script severing tests pass but are not proof of every natural melee hit mask.
- Attachment following and detachment pass transform probes. Throw/drop detachment, settling and normal Use reacquisition pass on Android; complete original scale/orientation and collision parity are not proven.
- Audio initializes, but audible output has not been independently verified.
- Interruptions, controllers, jump/menu and multi-touch need tests. Raised-shield combat and the Block touch button are verified; a bare hand has no shield protection.
- Native gameplay samples measure 118.98–119.68 displayed FPS in combat, the village opening and underwater. The combined save/load/exit fixture has pauses up to 266.72 ms; full-game performance is unproven. End-to-end input latency is unmeasured.

## Source map

- `SurrealEngine/Packages/Engine/Resources/Mesh/USkelModel.*`: Rune resource parser, compressed animation reader, CPU skinning, layered pose and attachment transforms.
- `SurrealEngine/Native/NRune.*`: Rune native bindings, joint queries/look, attach/detach, FrameSweep/SweepActors (including carried shields), ballistic CalcArcVelocity and offline session stats.
- `SurrealEngine/Packages/Engine/Actors/Pawn/UPawn_ReachWalking.cpp`: blocking goal contact counts as reachable; obstacle and vertical checks remain.
- `SurrealEngine/RuneCombat.h`: atomic UI requests for arena/campaign/save/load actions; Engine.cpp consumes it between frames.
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

### Sequential repeat caveat

After the no-MSAA diagnostic, restoring native 4x MSAA measured 54.375 displayed
FPS in another stationary Hel3a sample. CPU tick increased to 5.923 ms and the
combined GPU scene/resolve/postprocessing interval to 13.958 ms. The earlier
92.250 FPS sample is therefore not a stable sustained result. These sequential
runs do not isolate device state, and the source of this variation is unresolved.
Do not attribute the full difference to antialiasing or advertise a fixed gain.
The latest ARM headless suite passes, including SystemCoords, Core.VSize2D and
hidden-particle assertions.
