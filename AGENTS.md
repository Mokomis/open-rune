# Working on this repository

Read `CLAUDE.md` and `Android/README.md` before continuing. This is a private native Android Rune Classic prototype based on SurrealEngine; preserve upstream licensing and the NO-AI Code Rule. Keep changes in this repository and do not submit upstream PRs.

Preserve original game assets/saves and unrelated device settings. Experiment in `org.runeclassic.port` only. Do not commit original game binaries/assets, signing keys, local toolchains or build output. Keep diagnostic evidence distinct from proven gameplay. Use the existing local signing key for updates to the installed APK.

First goblin combat encounter is validated; read Docs/RunePort/COMBAT.md. Priorities: save/load and transitions, broader enemy/limb/weapon compatibility, then wider performance/thermal coverage. Synchronized Android frame pacing and the GSR comparison are implemented; read Docs/RunePort/UPSCALING.md before changing them. Read Docs/RunePort/PERFORMANCE.md. Rune now has its own verified 120 Hz refresh rule. Android reported a 120 Hz mode while the actual hardware was running at 60 Hz before that rule: verify SurfaceFlinger presentation timestamps and the SDM hardware FPS, not just dumpsys display. Preserve all other device rules.
