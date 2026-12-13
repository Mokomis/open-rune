#!/usr/bin/env python3
"""Packages the optional Open Rune Hexagon NPU companion plugin APK (org.runeclassic.port.npu).

Zero code, zero launcher icon, android:extractNativeLibs="true".
Contains Qualcomm QNN HTP runtime libraries in lib/arm64-v8a/ and DSP skel + model binaries in assets/npu/.
"""
import argparse
import os
import shutil
import subprocess
import tempfile
import zipfile
from pathlib import Path

MANIFEST_XML = """<?xml version="1.0" encoding="utf-8"?>
<manifest xmlns:android="http://schemas.android.com/apk/res/android"
    package="org.runeclassic.port.npu"
    android:versionCode="1"
    android:versionName="1.0.0">
    <uses-sdk android:minSdkVersion="28" android:targetSdkVersion="35" />
    <application
        android:label="Open Rune Hexagon NPU Plugin"
        android:hasCode="false"
        android:extractNativeLibs="true" />
</manifest>
"""

NATIVE_LIBS = [
    "libQnnHtp.so",
    "libQnnHtpV79Stub.so",
    "libQnnHtpV81Stub.so",
    "libQnnSystem.so",
]

ASSET_FILES = [
    "libQnnHtpV79Skel.so",
    "libQnnHtpV81Skel.so",
    "quicksrnet_medium_u8_v79_ctx_qnn.bin",
    "quicksrnet_medium_u8_v79_w_dq_6.bin",
    "quicksrnet_medium_u8_v81_ctx_qnn.bin",
]


def find_tool(sdk: Path, name: str) -> Path:
    bt_dir = sdk / "build-tools"
    versions = sorted([p for p in bt_dir.iterdir() if p.is_dir()], key=lambda p: p.name)
    for v in reversed(versions):
        for cand in (v / name, v / f"{name}.exe", v / f"{name}.bat"):
            if cand.is_file():
                return cand
    raise FileNotFoundError(f"Could not find {name} under {bt_dir}")


def find_android_jar(sdk: Path) -> Path:
    plat_dir = sdk / "platforms"
    versions = sorted([p for p in plat_dir.iterdir() if p.is_dir()], key=lambda p: p.name)
    for v in reversed(versions):
        jar = v / "android.jar"
        if jar.is_file():
            return jar
    raise FileNotFoundError(f"Could not find android.jar under {plat_dir}")


def main() -> None:
    p = argparse.ArgumentParser()
    p.add_argument("--sdk", type=Path, required=True)
    p.add_argument("--assets-dir", type=Path, required=True)
    p.add_argument("--output", type=Path, required=True)
    p.add_argument("--keystore", type=Path)
    p.add_argument("--ks-pass", default="pass:android")
    args = p.parse_args()

    aapt2 = find_tool(args.sdk, "aapt2")
    zipalign = find_tool(args.sdk, "zipalign")
    android_jar = find_android_jar(args.sdk)

    with tempfile.TemporaryDirectory() as td:
        tmp = Path(td)
        manifest = tmp / "AndroidManifest.xml"
        manifest.write_text(MANIFEST_XML, encoding="utf-8")

        assets_stage = tmp / "assets"
        npu_assets = assets_stage / "npu"
        npu_assets.mkdir(parents=True)
        added_assets = []
        for fname in ASSET_FILES:
            src = args.assets_dir / fname
            if src.is_file():
                shutil.copy2(src, npu_assets / fname)
                added_assets.append(fname)
        if not added_assets:
            raise RuntimeError(f"No NPU model/skel files found in {args.assets_dir}")

        base_apk = tmp / "base.apk"
        subprocess.run([
            str(aapt2), "link",
            "-o", str(base_apk),
            "-I", str(android_jar),
            "--manifest", str(manifest),
            "-A", str(assets_stage),
            "--min-sdk-version", "28",
            "--target-sdk-version", "35",
        ], check=True)

        # Add native QNN .so libraries into lib/arm64-v8a/
        added_libs = []
        with zipfile.ZipFile(base_apk, "a", compression=zipfile.ZIP_DEFLATED) as zf:
            for lname in NATIVE_LIBS:
                src = args.assets_dir / lname
                if src.is_file():
                    zf.write(src, f"lib/arm64-v8a/{lname}")
                    added_libs.append(lname)
        if "libQnnHtp.so" not in added_libs or "libQnnSystem.so" not in added_libs:
            raise RuntimeError(f"Missing required QNN libs in {args.assets_dir}: found {added_libs}")

        aligned_apk = tmp / "aligned.apk"
        subprocess.run([str(zipalign), "-f", "-p", "4", str(base_apk), str(aligned_apk)], check=True)

        args.output.parent.mkdir(parents=True, exist_ok=True)
        if args.keystore:
            apksigner = find_tool(args.sdk, "apksigner")
            subprocess.run([
                str(apksigner), "sign",
                "--ks", str(args.keystore),
                "--ks-pass", args.ks_pass,
                "--out", str(args.output),
                str(aligned_apk),
            ], check=True)
        else:
            shutil.copy2(aligned_apk, args.output)

        size_mb = args.output.stat().st_size / (1024 * 1024)
        print(f"Built {args.output} ({size_mb:.2f} MB) | libs={added_libs} | assets={added_assets}")


if __name__ == "__main__":
    main()
