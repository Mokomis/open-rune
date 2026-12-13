"""Merge actool's partial Info.plist (app icon / Top Shelf keys) into the app bundle's Info.plist."""
import plistlib
import sys

partial_path, bundle_plist_path = sys.argv[1], sys.argv[2]
with open(partial_path, "rb") as f:
    partial = plistlib.load(f)
with open(bundle_plist_path, "rb") as f:
    info = plistlib.load(f)
info.update(partial)
with open(bundle_plist_path, "wb") as f:
    plistlib.dump(info, f)
