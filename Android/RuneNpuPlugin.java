package org.runeclassic.port;

import android.content.Context;
import android.content.pm.ApplicationInfo;
import android.content.res.AssetManager;
import android.util.Log;
import java.io.File;
import java.io.FileOutputStream;
import java.io.InputStream;

/**
 * Discovers the optional Qualcomm Hexagon NPU upscaler plugin with zero core APK bloat.
 * Priority:
 *   1. Companion plugin APK (org.runeclassic.port.npu) -> nativeLibraryDir for QNN .so libs
 *      + extracts DSP skel & QuickSRNet context binary from plugin assets to files/npu/.
 *   2. Fallback folder: portable/npu/ or files/npu/ (for rooted/permissive handhelds).
 */
final class RuneNpuPlugin {
    static final String PLUGIN_PACKAGE = "org.runeclassic.port.npu";
    private static final String TAG = "OpenRuneNPU";

    static final class Paths {
        final String libDir;
        final String modelDir;
        final String source;
        final boolean ready;

        Paths(String libDir, String modelDir, String source, boolean ready) {
            this.libDir = libDir;
            this.modelDir = modelDir;
            this.source = source;
            this.ready = ready;
        }
    }

    static Paths resolve(Context context) {
        File modelCache = new File(context.getFilesDir(), "npu");
        // 1. Built-in NPU runtime bundled directly in Open Rune's APK
        try {
            String selfLibDir = context.getApplicationInfo().nativeLibraryDir;
            if (selfLibDir != null && new File(selfLibDir, "libQnnHtp.so").isFile()) {
                AssetManager am = context.getAssets();
                String[] files = am.list("npu");
                if (files != null && files.length > 0) {
                    modelCache.mkdirs();
                    for (String name : files) {
                        extractAssetIfNeeded(am, "npu/" + name, new File(modelCache, name));
                    }
                }
                if (new File(modelCache, "quicksrnet_medium_u8_v79_ctx_qnn.bin").isFile()) {
                    Log.i(TAG, "Using bundled Hexagon NPU runtime: libDir=" + selfLibDir + " modelDir=" + modelCache.getAbsolutePath());
                    return new Paths(selfLibDir, modelCache.getAbsolutePath(), "bundled", true);
                }
            }
        } catch (Exception e) {
            Log.w(TAG, "Bundled NPU check failed: " + e.toString());
        }

        // 2. Companion plugin APK (optional override)
        try {
            ApplicationInfo info = context.getPackageManager().getApplicationInfo(PLUGIN_PACKAGE, 0);
            String libDir = info.nativeLibraryDir;
            if (libDir != null && new File(libDir, "libQnnHtp.so").isFile()) {
                Context pluginCtx = context.createPackageContext(PLUGIN_PACKAGE, 0);
                AssetManager am = pluginCtx.getAssets();
                String[] files = am.list("npu");
                if (files != null && files.length > 0) {
                    modelCache.mkdirs();
                    for (String name : files) {
                        File dst = new File(modelCache, name);
                        extractAssetIfNeeded(am, "npu/" + name, dst);
                    }
                }
                boolean hasModel = new File(modelCache, "quicksrnet_medium_u8_v79_ctx_qnn.bin").isFile();
                Log.e(TAG, "Plugin APK probe: libDir=" + libDir + " modelDir=" + modelCache.getAbsolutePath() + " hasModel=" + hasModel);
                if (hasModel) {
                    return new Paths(libDir, modelCache.getAbsolutePath(), "plugin-apk", true);
                }
            }
        } catch (Exception e) {
            Log.e(TAG, "Companion plugin APK probe failed: " + e.toString());
        }

        // 2. Fallback: portable/npu/ or files/npu/
        File ext = context.getExternalFilesDir(null);
        File[] candidates = ext != null
            ? new File[]{ new File(ext, "portable/npu"), new File(ext, "npu"), modelCache }
            : new File[]{ modelCache };
        for (File dir : candidates) {
            if (dir != null && new File(dir, "libQnnHtp.so").isFile() &&
                new File(dir, "quicksrnet_medium_u8_v79_ctx_qnn.bin").isFile()) {
                Log.i(TAG, "Using folder fallback NPU plugin: " + dir.getAbsolutePath());
                return new Paths(dir.getAbsolutePath(), dir.getAbsolutePath(), "folder", true);
            }
        }
        return new Paths("", "", "none", false);
    }

    private static void extractAssetIfNeeded(AssetManager am, String assetPath, File dst) {
        try (InputStream in = am.open(assetPath)) {
            long expected = in.available();
            if (dst.isFile() && expected > 0 && dst.length() == expected) return;
            File tmp = new File(dst.getParentFile(), dst.getName() + ".tmp");
            try (FileOutputStream out = new FileOutputStream(tmp)) {
                byte[] buf = new byte[65536];
                int n;
                while ((n = in.read(buf)) > 0) out.write(buf, 0, n);
            }
            if (dst.exists()) dst.delete();
            tmp.renameTo(dst);
            Log.i(TAG, "Extracted plugin asset " + assetPath + " -> " + dst.getAbsolutePath());
        } catch (Exception e) {
            Log.w(TAG, "Failed extracting " + assetPath + ": " + e.getMessage());
        }
    }
}
