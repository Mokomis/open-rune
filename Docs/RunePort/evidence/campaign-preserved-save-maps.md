# Preserved prototype save-map identification

Date: October 24, 2026. This is an offline, read-only inspection of the pre-campaign backup, not a runtime load test or proof of the original text of `SE-User.ini`.

The backup is `work/rune-classic/analysis/pre-campaign-prototype-data.tar`, relative to the task workspace. It includes the prototype's normal save packages and `System/User.ini`, but **does not include `System/SE-User.ini`**. Early isolated campaign tests wrote map-name entries into the latter before validation metadata was moved into per-slot sidecars. The parent subsequently verified that all four normal save-package byte hashes remained unchanged.

## Identification results

| Backup member | SHA-256 | Package GUID bytes | Serialized LevelInfo title |
| --- | --- | --- | --- |
| `files/game/Save/Save10.rsa` | `6d3e6d36bc617cb12ee66a09bf40edfa3bd048cbaaedf1d73d28fcc2750a1d98` | `0dbd11683c1cd24aa249bc6b51020fc0` | `DM-Hildir` |
| `files/game/Save/Save10.rsa.old` | `8aa0e9ba6d4f3e0d6fe9a492504b1f1d001462b892fb160309d03c44ae0c3d83` | `0dbd11683c1cd24aa249bc6b51020fc0` | `DM-Hildir` |
| `files/game/Save/Save0.rsa` | `ef85b744793090fd1a74cc1f240c46b1fc66fb119f803f8b7bff9cd340916539` | `0dbd11683c1cd24aa249bc6b51020fc0` | `DM-Hildir` |
| `files/game/Save/Save0.rsa.old` | `b3967056bcad8c32aaf66f9e8c134c6077667d9cb374d34226c70abbd44743d2` | `0dbd11683c1cd24aa249bc6b51020fc0` | `DM-Hildir` |

All four GUIDs uniquely matched `DM-Hildir.run` among the local original maps. Their `LevelInfo0.Author` was also `Mick"VerMoorD"Beard`. GUIDs above are the raw 16 header bytes in file order, not formatted UUIDs.

The separate desktop files are different:

| Desktop file | SHA-256 | Package GUID bytes | Serialized LevelInfo title |
| --- | --- | --- | --- |
| `work/rune-classic/Save/Save10.rsa` | `e4ce5564fe4cba6c3902f60c95e694bf03b11d40f348ab0eb02505671eb0e774` | `733b8d682b9cd411a8560080c8462b4d` | `Return to Wotenkeld` |
| `work/rune-classic/Save/Save10.rsa.old` | `9b389c13c252a922ba88f4ab9431415cd85a57b4232586408612b8d1853739c9` | `733b8d682b9cd411a8560080c8462b4d` | `Return to Wotenkeld` |

Those GUIDs uniquely matched `VillageRuin.run`. Consequently the desktop `System/SE-User.ini` entry `MapName10=VillageRuin` is not suitable for the app's preserved saves.

## Metadata repair implied by the packages

The correct map associations for the unchanged app packages are:

```ini
MapName0=DM-Hildir
MapName10=DM-Hildir
```

These are package-derived repairs, not a claim to have recovered the previous `SE-User.ini` byte contents. Test-created `MapName90` and `MapName91` can be removed only after confirming that corresponding normal save files are absent. Retain the newly tested normal quick-save slot9 association and all unrelated keys. This inspection did not perform the metadata repair.

Do not infer the map from the native `Level` object's URL alone: all four backed-up app saves contained `Map=Index.run` there. The prototype's desktop saves contained `Index.unr`. The matching map GUID plus serialized LevelInfo title supplied the identification.

## Reproduce without extracting or modifying files

Run the following from the engine repository root with Python 3. It reads the tar members directly, uses the package-reader definitions already in the repository without executing that script's inventory-writing entry point, matches header GUIDs, and decodes the tagged LevelInfo title/author properties. No binary game or save data is embedded in this document.

```python
from pathlib import Path
import collections
import hashlib
import struct
import tarfile

# Load only reader/parser definitions, avoiding inventory.py's top-level writes.
source = Path("Tools/RuneRecovery/inventory.py").read_text()
definitions = source[source.index("class Reader:"):source.index("pe_inventory = []")]
exec(compile(definitions, "inventory-reader-definitions", "exec"), globals())

class Blob:
    def __init__(self, name, data):
        self.name, self.data = name, data
    def read_bytes(self):
        return self.data

root = Path("../rune-classic")
map_guids = {}
for path in (root / "Maps").glob("*.run"):
    data = path.read_bytes()
    assert struct.unpack_from("<I", data)[0] == 0x9E2A83C1
    assert struct.unpack_from("<H", data, 4)[0] >= 68
    map_guids.setdefault(data[36:52].hex(), []).append(path.name)

with tarfile.open(root / "analysis/pre-campaign-prototype-data.tar") as archive:
    files = [Blob(member.name, archive.extractfile(member).read())
             for member in archive.getmembers()
             if member.isfile() and "/Save/" in member.name]
files += [Blob(str(path), path.read_bytes())
          for path in (root / "Save").glob("*") if path.is_file()]

for blob in files:
    table = package(blob)
    assert table["version"] >= 68
    guid = blob.data[36:52].hex()
    print(blob.name, table["sha256"], guid, map_guids.get(guid))
    for obj in table["exports"]:
        if obj["type"] != "LevelInfo":
            continue
        reader = Reader(blob.data, obj["offset"])
        if int(obj["flags"], 16) & 0x02000000:  # HasStack
            function = reader.index()
            reader.index()                     # state reference
            reader.read(12)                    # probe mask and latent index
            if function:
                reader.index()                 # bytecode offset
        while True:
            name = table["names"][reader.index()]
            if name == "None":
                break
            info = reader.read(1)[0]
            kind, size_code = info & 15, (info >> 4) & 7
            if kind == 10:                     # struct type name
                reader.index()
            size = ([1, 2, 4, 12, 16][size_code] if size_code < 5 else
                    int.from_bytes(reader.read([1, 2, 4][size_code - 5]), "little"))
            if info & 128 and kind != 3:       # non-bool array index
                first = reader.read(1)[0]
                if first >= 128:
                    reader.read(3 if first >= 192 else 1)
            value = reader.read(size)
            if name in ("Title", "Author") and kind == 13:
                print(" ", obj["name"], name, repr(Reader(value).string()))
```
