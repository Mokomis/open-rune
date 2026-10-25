# Rune Classic Android prototype

Native ARM64 Android adaptation of SurrealEngine for Rune Classic 1.11. This is a private development and reverse-engineering handoff, with incomplete gameplay support.

**Start with [CLAUDE.md](CLAUDE.md).** It contains the current state, exact build/deploy commands, known failures, evidence locations and next priorities.

- [Build and device testing](Android/README.md)
- [Adaptive sharpening, filtering and shadow controls](Docs/RunePort/CLARITY.md)
- [Investigation and measured results](Docs/RunePort/INVESTIGATION.md)
- [Native evidence and runtime logs](Docs/RunePort/evidence/)
- [Recovery tools and recovered UnrealScript](Tools/RuneRecovery/README.md)
- [Upstream project README](Docs/Upstream-README.md)

The installed prototype runs natively on OPPO Pad Mini OPD2515 with Vulkan at 2520×1680. Goblin, snow-beast and dwarf mech combat, shields, touch weapon/food pickup, rope release, isolated save/load and selected original level transitions pass bounded checks. The opening village and ship cinematics each have verified natural transitions. Full campaign compatibility is not established; save/load and map transitions still pause briefly. See [latest playability](Docs/RunePort/PLAYABILITY.md), [campaign expansion](Docs/RunePort/CAMPAIGN-EXPANSION.md) and the [remaining route checklist](Docs/RunePort/CAMPAIGN-ROUTE.md).

Native4x short samples reach about120 displayed FPS in the tested encounters. Earlier sustained renderer runs varied with available GPU clocks, so this is not a sustained120FPS claim. [Renderer fixes and limitations](Docs/RunePort/RENDERER-FIXES.md) records the current defaults and evidence.

## Source and assets

The engine source retains upstream history from [SurrealEngine](https://github.com/dpjudas/SurrealEngine), based on commit `a041728695b929fb51b019f8387bb42cc19cbf19`. SDL2 is an external pinned dependency, documented in the build guide. See [LICENSE.md](LICENSE.md) and [Rune model attribution](Docs/RuneModel-THIRD-PARTY.txt).

The full original game installation, saves, personal settings, local toolchains and signing key are excluded. You need your own installed Rune Classic 1.11 assets. Recovered UnrealScript and native pseudocode are private research material from the user's installation, not a newly licensed game-source release. Keep this repository private. The APK and diagnostic archives are attached to the private prototype release.

Upstream requests that AI-authored changes stay in a fork: see [NO-AI Code Rule.md](NO-AI%20Code%20Rule.md). Do not submit this work upstream.

The inherited desktop CI workflow is manual-only in this repository; pushing the handoff does not launch a multi-platform build matrix.
