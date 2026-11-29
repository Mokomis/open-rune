November 7, 2026: Windows is the active development host at C:/OpenRune/work/OpenRune-main.
Read WINDOWS-WORKSPACE.md before work. The Mac is a controller via ~/Developer/OpenRune-control.
Older Mac/iCloud copies are preserved recovery sources, not the active checkout. Some unavailable
cloud files were recovered from saved Windows versions and edit records; see C:/OpenRune/migration
for provenance and outstanding byte-level verification. Do not overwrite new Windows edits with
an older Mac recovery. No texture generation, hosting, commits, pushes or publication are implied.

# Working on this repository

Read `CLAUDE.md` and `Android/README.md` before continuing. This is a private native Android Open Rune project for Rune Classic based on SurrealEngine; preserve upstream licensing and the NO-AI Code Rule. Keep changes in this repository and do not submit upstream PRs.

Preserve original game assets/saves and unrelated device settings. Experiment in `org.runeclassic.port` only. Do not commit original game binaries/assets, signing keys, local toolchains or build output. Keep diagnostic evidence distinct from proven gameplay. Use the existing local signing key for updates to the installed APK.

Read Docs/RunePort/CAMPAIGN.md and DYNAMIC-JOINTS.md for current camera, combat, save/load and stage FPS coverage; COMBAT.md is the earlier goblin milestone. Prioritize broader campaign compatibility and correct displayed FPS. The user deprioritized heat testing and requested native-only FPS testing. Keep save fixtures isolated with --save-directory; do not overwrite normal slots for tests. Synchronized Android frame pacing and the GSR comparison are implemented; read Docs/RunePort/UPSCALING.md before changing them. Read Docs/RunePort/PERFORMANCE.md. On October 28 the user changed Open Rune to 120 Hz / 120 FPS with pacing on; preserve that choice. Its earlier forced 144 Hz OPPO rule is historical; see Docs/RunePort/FRAME-RATE-REFRESH.md and the latest timing checkpoint. Android reported a 120 Hz mode while the actual hardware was running at 60 Hz before that rule: verify SurfaceFlinger presentation timestamps and the SDM hardware FPS, not just dumpsys display. Preserve all other device rules.

For Android control changes, test real on-screen buttons. A direct engine-key probe missed the Ctrl/LControl mismatch; read Docs/RunePort/TOUCH-PICKUP.md and use android_touch_pickup.py.
