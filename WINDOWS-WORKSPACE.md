# Open Rune Windows primary workspace

Windows is the active development host as of November 7, 2026. The Mac remains
the controller and communication interface. Source: `C:/OpenRune/work/OpenRune-main`.
The previous Windows checkouts and the original Mac checkout are preserved.

## Work and test

On the Mac use `/Users/rwillmore/Developer/OpenRune-control/winwork.py`:

- `status`: current Windows Git state.
- `build`: MSVC environment, CMake configuration and native Windows build.
- `tests`: explicitly build excluded test targets, run the Network CTest directory,
  run the physics executable, discovery tests and the production texture tests.
- `run -- PROGRAM ARGS...`: execute a command from the Windows source directory.
- `get relative/file` and `put relative/file`: retrieve/edit/conditionally upload a
  file. Uploads verify the fetched hash and save the previous file in edit-backups.

Build: `build-windows/SurrealEngine.exe`. Build entry point:
`C:/OpenRune/migration/build-main.cmd`. Game: `C:/OpenRune/work/rune-classic`.
Project image Python: `C:/OpenRune/tools/python/Scripts/python.exe`.
Native Windows toolchain/dependencies and discovery Node modules are prepared.

The root CTest directory has no registered tests. Use `build-windows/Network`;
its executables are excluded from the normal application build and must be built
explicitly first. `test_tiling.py` is a standalone optional model experiment
requiring a model argument, not a unittest-discovery module. Production texture
checks use `test_remaster*.py`. Recipe paths are normalized with forward slashes.

## Texture production and archives

Active working queue:
`C:/OpenRune/production/RemasterProduction/continuation-20261104/queue.json`.
Its relative source inputs resolve against
`C:/OpenRune/outputs/texture-production-20261104/inputs/source`.
The working record paths are rebased; exact original receipts remain archived.
Raw images available at migration are under `C:/OpenRune/production/generated-images`.
Existing pack production/artwork/build tools remain under
`C:/OpenRune/outputs/texture-production-20261104`.
Latest previously validated full pack: `packs/OpenRune-Materials-v2-20261104-continuation-013`.
No new artwork or generation is authorized by this handoff. The creative queue
is not complete; preserve approved/held/pending decisions and cosmetic suspects.

Verified archives in `C:/OpenRune/migration`:
`mac-artifacts-20261107.tar.gz`, `mac-texturepacks-20261107.tar.gz`, and
`raw-generated-images-20261107.tar.gz`. Full Mac packs are archived, not installed
over the existing Windows pack. Archived original prompts/hashes are unchanged;
working path rebasing is recorded in path-rebase-manifest.json.

## Validation and provenance

The full native Windows application builds. Networking, discovery, physics,
actual native combat, corpse motion/pickup and a real bot lift traversal were
checked with isolated fixtures. Retail package hashes match the Mac fixture.
These are bounded checks, not a new full campaign, public NAT or GPU benchmark.
November 7 per-platform GPU qualification: native/4x-AA ABBA captures show
13-17% lower frame time on the Mac and 7.4-8.7% on OPD2515 with Qualcomm's Adreno 829
driver. The two paths default on for Apple and that tested Android GPU/driver;
Turnip and other Android GPUs retain their previous defaults. Windows measured
only 1.6-2.0% lower mean frame time, so its new paths remain off. Windows captures
were 3840x2160; Mac captures 2816x1762; Android 2520x1680. Each result is local to
its platform/fixture. Evidence is in C:/OpenRune/outputs/shader-deployment-20261107
and the matching Mac OpenRuneArtifacts folder.

`source-provenance.json`, `cloud-recovery-pending.json`, source manifests and
recovered-source-hash-proofs.json distinguish direct/saved Mac bytes, exact indexed
blobs, saved-edit reconstruction and preserved Windows versions. Source originally
trapped in iCloud cannot all be certified byte-identical. Four documentation files
and several historical Mac/ADB test scripts may still need recovery; consult the
current list, not this approximate description. Duplicate cloud conflict copies
are quarantined and are not compiled. Do not delete the Mac/iCloud originals.
A migration source snapshot preserves the initial assembled working version for
future comparisons. Later cloud recovery must not overwrite newer Windows edits.

The new root is a private working copy of the existing Git history with local
changes. No commits, pushes, publishing or remote access changes were performed.
Do not submit AI-authored changes upstream. Keep original game assets and saves,
private runtime invitations, signing keys and generated artwork outside Git.

## Platform boundaries

This establishes native Windows builds/tests and Windows-local texture work.
Mac builds/render measurements still require the Mac. Android native builds and unsigned packaging now work on Windows using
C:/OpenRune/tools/android-sdk (NDK r27, build tools 36, platform 35), pinned SDL
at C:/OpenRune/deps/SDL2 and the existing shared JDK 21. Sign on the Mac with the
protected original key, then install in place. Never generate a replacement key
for an existing installation or distribute private keys. No credentials were moved.
Graphical remote-desktop automation is not configured by the SSH helper; local
Windows playtesting and CLI/engine capture tests remain separate from UI control.
