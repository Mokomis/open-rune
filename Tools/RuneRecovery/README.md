# Rune recovery tools

These scripts recover and inspect the user's own Rune Classic 1.11 installation. They are investigation utilities, not a complete game-source build pipeline.

`recovered-scripts/` preserves the 3,015 extracted TextBuffers, including version duplicates. The extraction manifest is `../../Docs/RunePort/evidence/recovered-script-manifest.json`. Preserve its paths relative to the game root when comparing hashes. Native evidence and package inventories are in that evidence directory too.

Use Python 3.14 (the tested local interpreter) and `pip install -r requirements.txt` in an isolated environment. Set `RUNE_GAME_ROOT` to your existing local game folder, and optionally `RUNE_ANALYSIS_DIR` for output. Both System and Meshes are required. The original scripts imported `inventory` for shared functions and that import also regenerates package/PE inventories, so downstream tools require the original System binaries even when their main task is model parsing.

```sh
export RUNE_GAME_ROOT=/absolute/path/to/your/RuneClassic
export RUNE_ANALYSIS_DIR=/absolute/path/to/analysis
python inventory.py
python extract_scripts.py
python read_ragnar.py
export RUNE_OUTPUT_DIR=/absolute/path/to/previews
python render_ragnar.py
```

Extraction expects a new `recovered-scripts` destination under the game root; do not run it over existing output. `read_ragnar.py` uses the saved players.ums inventory; see its exact input path before rerunning. Existing retained evidence is sufficient for reading the handoff without re-executing recovery.

`decompile_*.py` and `batch_native.py` launch a temporary pinned REA 6.3.0 MCP server using npx. Configure an existing Ghidra installation with `GHIDRA_INSTALL_DIR` and Java 21 with `JAVA_HOME`. The decompile scripts default to the original Mac paths only when those variables are absent. They analyze supplied original binaries; the binaries are not in this repository. Existing retained native evidence is usually preferable to reopening the same analysis.

Model decoding/conversion references UE Viewer commit `a0bfb468d42be831b126632fd8a0ae6b3614f981` (MIT; Konstantin Nosov). See `../../Docs/RuneModel-THIRD-PARTY.txt`. Recovered game scripts and pseudocode are private research material from the user's installation; their presence does not grant a new redistribution license.
