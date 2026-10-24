# Working on this repository

Read `CLAUDE.md` and `Android/README.md` before continuing. This is a private native Android Rune Classic prototype based on SurrealEngine; preserve upstream licensing and the NO-AI Code Rule. Keep changes in this repository and do not submit upstream PRs.

Preserve original game assets/saves and unrelated device settings. Experiment in `org.runeclassic.port` only. Do not commit original game binaries/assets, signing keys, local toolchains or build output. Keep diagnostic evidence distinct from proven gameplay. Use the existing local signing key for updates to the installed APK.

Priorities: Android display sizing/orientation, measured rendering/frame-pacing improvements, one validated enemy encounter, then save/load and transitions. Device policy should follow live measurements; Rune was already allowed 120 Hz without a refresh exception.
