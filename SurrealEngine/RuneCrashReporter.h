#pragma once
#include <string>

namespace RuneCrashReporter {

// Installs OS crash handlers (SEH on Windows, POSIX signals on macOS/Linux/Android,
// plus std::set_terminate) and sets the directory where last-crash.txt is written.
void Install(const std::string& reportDirectory);

// Updates crash context metadata (safe to call from any thread).
void SetGpuInfo(const std::string& gpuName, const std::string& driverInfo);
void SetMap(const std::string& mapName);
void RecordLog(const std::string& line);

// Queries and manages saved crash reports.
bool HasPendingCrash();
void ClearPendingCrash();
bool HasCrashReport();
std::string ReportDirectory();
std::string ReportFilePath();
std::string ReadCrashReport();
std::string SummaryLine();

// Builds a pre-filled GitHub issue URL (bounded for browser URL limits).
std::string BuildGitHubIssueUrl(bool includeCrashReport = true);

// Writes a verified synthetic test crash report (for automated/manual testing).
bool WriteTestCrashReport(const std::string& reason = "Manual crash-reporter self-test");

} // namespace RuneCrashReporter
