# Rune Classic Android prototype

Native ARM64 Android adaptation of SurrealEngine for Rune Classic 1.11. This is a private development and reverse-engineering handoff, with incomplete gameplay support.

**Start with [CLAUDE.md](CLAUDE.md).** It contains the current state, exact build/deploy commands, known failures, evidence locations and next priorities.

- [Build and device testing](Android/README.md)
- [Investigation and measured results](Docs/RunePort/INVESTIGATION.md)
- [Native evidence and runtime logs](Docs/RunePort/evidence/)
- [Recovery tools and recovered UnrealScript](Tools/RuneRecovery/README.md)
- [Upstream project README](Docs/Upstream-README.md)

The installed prototype renders Rune on OPPO Pad Mini OPD2515 with Vulkan, accepts basic touch movement/look/attack input, and passes controlled walking and stool-destruction tests. Enemy encounters, campaign progression and save/load are not validated. Display sizing/orientation remains a known issue. Short walking tests measured about 60 FPS before a per-app 120 Hz request and about 69 FPS after it; this is not a sustained-performance guarantee.

## Source and assets

The engine source retains upstream history from [SurrealEngine](https://github.com/dpjudas/SurrealEngine), based on commit `a041728695b929fb51b019f8387bb42cc19cbf19`. SDL2 is an external pinned dependency, documented in the build guide. See [LICENSE.md](LICENSE.md) and [Rune model attribution](Docs/RuneModel-THIRD-PARTY.txt).

The full original game installation, saves, personal settings, local toolchains and signing key are excluded. You need your own installed Rune Classic 1.11 assets. Recovered UnrealScript and native pseudocode are private research material from the user's installation, not a newly licensed game-source release. Keep this repository private. The APK and diagnostic archives are attached to the private prototype release.

Upstream requests that AI-authored changes stay in a fork: see [NO-AI Code Rule.md](NO-AI%20Code%20Rule.md). Do not submit this work upstream.

The inherited desktop CI workflow is manual-only in this repository; pushing the handoff does not launch a multi-platform build matrix.
