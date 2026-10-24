# Retained investigation evidence

These files preserve the investigation's native pseudocode, REA JSON records, package inventories and runtime/build logs. They include failed intermediate attempts; do not infer current status from an arbitrary log. Start with `../../../CLAUDE.md` and `../INVESTIGATION.md`.

Native `Engine.*.cpp` files are Ghidra pseudocode, not buildable original source. JSON Evidence IDs are session/provenance references; retained files preserve the analysis when the original REA session no longer exists. Snapshot JSON can be large and may need focused searching.

Important final/control logs are listed in CLAUDE.md. Original source/evidence line endings and whitespace are preserved for hash/provenance comparisons. The recovered-script manifest paths are relative to the original game-copy root; in this repository scripts live under `Tools/RuneRecovery/`.
