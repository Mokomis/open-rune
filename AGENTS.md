# Working on this repository

Read `CLAUDE.md` and `Android/README.md` before continuing. This is a private native Android Rune Classic prototype based on SurrealEngine; preserve upstream licensing and the NO-AI Code Rule. Keep changes in this repository and do not submit upstream PRs.

Preserve original game assets/saves and unrelated device settings. Experiment in `org.runeclassic.port` only. Do not commit original game binaries/assets, signing keys, local toolchains or build output. Keep diagnostic evidence distinct from proven gameplay. Use the existing local signing key for updates to the installed APK.

Read Docs/RunePort/CAMPAIGN.md and DYNAMIC-JOINTS.md for current camera, combat, save/load and stage FPS coverage; COMBAT.md is the earlier goblin milestone. Prioritize broader campaign compatibility and correct displayed FPS. The user deprioritized heat testing and requested native-only FPS testing. Keep save fixtures isolated with --save-directory; do not overwrite normal slots for tests. Synchronized Android frame pacing and the GSR comparison are implemented; read Docs/RunePort/UPSCALING.md before changing them. Read Docs/RunePort/PERFORMANCE.md. Rune now has its own verified 120 Hz refresh rule. Android reported a 120 Hz mode while the actual hardware was running at 60 Hz before that rule: verify SurfaceFlinger presentation timestamps and the SDM hardware FPS, not just dumpsys display. Preserve all other device rules.

For Android control changes, test real on-screen buttons. A direct engine-key probe missed the Ctrl/LControl mismatch; read Docs/RunePort/TOUCH-PICKUP.md and use android_touch_pickup.py.
