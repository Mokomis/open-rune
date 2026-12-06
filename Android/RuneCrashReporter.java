package org.runeclassic.port;

import android.content.ClipData;
import android.content.ClipboardManager;
import android.content.Context;
import android.content.Intent;
import android.net.Uri;
import android.os.Build;

import java.io.BufferedReader;
import java.io.File;
import java.io.FileInputStream;
import java.io.FileOutputStream;
import java.io.InputStreamReader;
import java.io.PrintWriter;
import java.io.StringWriter;
import java.net.URLEncoder;
import java.nio.charset.StandardCharsets;

final class RuneCrashReporter {
    private static boolean installed = false;

    static void install(final Context context) {
        if (installed || context == null) return;
        installed = true;
        final Context app = context.getApplicationContext();
        final Thread.UncaughtExceptionHandler previous = Thread.getDefaultUncaughtExceptionHandler();
        Thread.setDefaultUncaughtExceptionHandler((thread, throwable) -> {
            try {
                writeJavaCrash(app, thread, throwable);
            } catch (Throwable ignored) {}
            if (previous != null) previous.uncaughtException(thread, throwable);
        });
    }

    private static File[] candidateDirs(Context context) {
        File ext = context.getExternalFilesDir(null);
        File internal = context.getFilesDir();
        File cfg = new File(internal, "config/SurrealEngine");
        return ext != null
            ? new File[]{cfg, ext, new File(ext, "Saves"), internal, new File(internal, "Saves"), new File(internal, "SurrealEngine")}
            : new File[]{cfg, internal, new File(internal, "Saves"), new File(internal, "SurrealEngine")};
    }

    static File reportFile(Context context) {
        File best = null;
        for (File dir : candidateDirs(context)) {
            if (dir == null) continue;
            File f = new File(dir, "last-crash.txt");
            if (f.isFile() && (best == null || f.lastModified() > best.lastModified())) best = f;
        }
        return best;
    }

    static boolean hasPendingCrash(Context context) {
        for (File dir : candidateDirs(context)) {
            if (dir == null) continue;
            if (new File(dir, "last-crash-pending.flag").isFile() && new File(dir, "last-crash.txt").isFile())
                return true;
        }
        return false;
    }

    static void clearPendingCrash(Context context) {
        for (File dir : candidateDirs(context)) {
            if (dir == null) continue;
            File flag = new File(dir, "last-crash-pending.flag");
            if (flag.exists()) flag.delete();
        }
    }

    static boolean hasCrashReport(Context context) {
        return reportFile(context) != null;
    }

    static String readCrashReport(Context context) {
        File f = reportFile(context);
        if (f == null || !f.isFile()) return "";
        StringBuilder sb = new StringBuilder();
        try (BufferedReader r = new BufferedReader(new InputStreamReader(new FileInputStream(f), StandardCharsets.UTF_8))) {
            String line;
            while ((line = r.readLine()) != null) sb.append(line).append('\n');
        } catch (Throwable ignored) {}
        return sb.toString();
    }

    static String summaryLine(Context context) {
        String text = readCrashReport(context);
        if (text.isEmpty()) return "No crash report recorded yet.";
        for (String line : text.split("\n")) {
            if (line.startsWith("Crash:")) return line;
        }
        return "Crash report saved at last-crash.txt";
    }

    private static void writeJavaCrash(Context context, Thread thread, Throwable throwable) {
        File dir = context.getExternalFilesDir(null);
        if (dir == null) dir = context.getFilesDir();
        if (dir == null) return;
        dir.mkdirs();
        StringWriter sw = new StringWriter();
        throwable.printStackTrace(new PrintWriter(sw));
        StringBuilder sb = new StringBuilder();
        sb.append("Open Rune Crash Report (Android UI/Java)\n");
        sb.append("========================================\n");
        sb.append("Version: ").append(RuneUpdates.identity()).append('\n');
        sb.append("Device: ").append(Build.MANUFACTURER).append(' ').append(Build.MODEL)
          .append(" (Android ").append(Build.VERSION.RELEASE).append(" / API ").append(Build.VERSION.SDK_INT).append(")\n");
        sb.append("Thread: ").append(thread != null ? thread.getName() : "unknown").append('\n');
        sb.append("Crash: ").append(throwable.getClass().getName())
          .append(": ").append(throwable.getMessage() != null ? throwable.getMessage() : "").append("\n\n");
        sb.append("Stack trace:\n").append(sw.toString());
        try (FileOutputStream out = new FileOutputStream(new File(dir, "last-crash.txt"))) {
            out.write(sb.toString().getBytes(StandardCharsets.UTF_8));
        } catch (Throwable ignored) {}
        try (FileOutputStream out = new FileOutputStream(new File(dir, "last-crash-pending.flag"))) {
            out.write("1\n".getBytes(StandardCharsets.UTF_8));
        } catch (Throwable ignored) {}
    }

    static boolean openGitHubIssue(Context context) {
        clearPendingCrash(context);
        String crash = readCrashReport(context);
        boolean hasCrash = !crash.isEmpty();
        String logTail = "";
        if (!hasCrash) {
            File nativeLog = new File(context.getFilesDir(), "native-run.log");
            if (nativeLog.isFile() && nativeLog.length() > 0) {
                try {
                    byte[] raw = java.nio.file.Files.readAllBytes(nativeLog.toPath());
                    int start = Math.max(0, raw.length - 1500);
                    logTail = new String(raw, start, raw.length - start, StandardCharsets.UTF_8).trim();
                } catch (Throwable ignored) {}
            }
        }

        // Also copy full report to clipboard so users can paste the complete log if needed.
        if (hasCrash || !logTail.isEmpty()) {
            try {
                ClipboardManager cm = (ClipboardManager) context.getSystemService(Context.CLIPBOARD_SERVICE);
                if (cm != null) cm.setPrimaryClip(ClipData.newPlainText("Open Rune Crash Report", hasCrash ? crash : logTail));
            } catch (Throwable ignored) {}
        }

        String title = (hasCrash ? "Crash report: " : "Bug report: ") + RuneUpdates.identity() + " on Android";
        StringBuilder body = new StringBuilder();
        body.append("## Environment\n");
        body.append("- **Open Rune:** ").append(RuneUpdates.identity()).append('\n');
        body.append("- **Device:** ").append(Build.MANUFACTURER).append(' ').append(Build.MODEL)
            .append(" (Android ").append(Build.VERSION.RELEASE).append(" / API ").append(Build.VERSION.SDK_INT).append(")\n\n");
        body.append("## What happened?\n(Describe what you were doing right before the issue or crash.)\n\n");
        if (hasCrash) {
            String trimmed = crash.length() > 1500
                ? crash.substring(0, 1500) + "\n... (truncated; full report copied to clipboard)\n"
                : crash;
            body.append("## Crash Report (`last-crash.txt`)\n```\n").append(trimmed).append("\n```\n");
        } else if (!logTail.isEmpty()) {
            body.append("## Recent Engine Log (`native-run.log`)\n```\n").append(logTail).append("\n```\n");
        }

        try {
            String url = "https://github.com/Mokomis/open-rune/issues/new?title="
                + URLEncoder.encode(title, "UTF-8")
                + "&body=" + URLEncoder.encode(body.toString(), "UTF-8");
            Intent intent = new Intent(Intent.ACTION_VIEW, Uri.parse(url));
            intent.addFlags(Intent.FLAG_ACTIVITY_NEW_TASK);
            context.startActivity(intent);
            return true;
        } catch (Throwable ignored) {
            return false;
        }
    }

    static boolean shareCrashLog(Context context) {
        String crash = readCrashReport(context);
        if (crash.isEmpty()) return false;
        try {
            Intent intent = new Intent(Intent.ACTION_SEND);
            intent.setType("text/plain");
            intent.putExtra(Intent.EXTRA_SUBJECT, "Open Rune Crash Report (" + RuneUpdates.identity() + ")");
            intent.putExtra(Intent.EXTRA_TEXT, crash);
            Intent chooser = Intent.createChooser(intent, "Share Open Rune crash report");
            chooser.addFlags(Intent.FLAG_ACTIVITY_NEW_TASK);
            context.startActivity(chooser);
            return true;
        } catch (Throwable ignored) {
            return false;
        }
    }
}
