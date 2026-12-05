#include "Precomp.h"
#include "RuneCrashReporter.h"
#include "OpenRuneVersion.h"
#include <atomic>
#include <cstdio>
#include <cstring>
#include <ctime>
#include <exception>
#include <filesystem>
#include <fstream>
#include <mutex>
#include <sstream>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <io.h>
#include <fcntl.h>
#else
#include <csignal>
#include <fcntl.h>
#include <unistd.h>
#if defined(__ANDROID__)
#include <unwind.h>
#include <dlfcn.h>
#elif defined(__APPLE__) || defined(__linux__)
#include <execinfo.h>
#endif
#endif

namespace RuneCrashReporter {

namespace {

constexpr size_t kLogSlots = 48;
constexpr size_t kLogLineMax = 200;

struct CrashState {
    char reportDir[1024] = {};
    char reportPath[1088] = {};
    char pendingPath[1088] = {};
    char gpuInfo[256] = "Unknown GPU";
    char mapName[160] = "None";
    char logRing[kLogSlots][kLogLineMax] = {};
    std::atomic<uint32_t> logWriteIndex{0};
    std::atomic<bool> installed{false};
    std::atomic<bool> writing{false};
    std::mutex metaMutex;
};

CrashState& State() {
    static CrashState s;
    return s;
}

const char* PlatformName() {
#if defined(__ANDROID__)
    return "Android ARM64";
#elif defined(__APPLE__)
    return "macOS ARM64";
#elif defined(_WIN32)
    return "Windows x64";
#elif defined(__linux__)
    return "Linux x64";
#else
    return "Unknown";
#endif
}

void CopyCString(char* dst, size_t dstSize, const std::string& src) {
    if (!dst || dstSize == 0) return;
    size_t n = std::min(src.size(), dstSize - 1);
    if (n > 0) std::memcpy(dst, src.data(), n);
    dst[n] = '\0';
}

void WriteRaw(int fd, const char* text) {
    if (fd < 0 || !text) return;
    size_t len = std::strlen(text);
    while (len > 0) {
#ifdef _WIN32
        int wrote = _write(fd, text, static_cast<unsigned int>(len));
#else
        ssize_t wrote = ::write(fd, text, len);
#endif
        if (wrote <= 0) break;
        text += wrote;
        len -= static_cast<size_t>(wrote);
    }
}

void WriteHex(int fd, uintptr_t value) {
    char buf[24];
    buf[0] = '0';
    buf[1] = 'x';
    static const char hex[] = "0123456789abcdef";
    int pos = 2;
    bool started = false;
    for (int shift = static_cast<int>(sizeof(uintptr_t) * 8) - 4; shift >= 0; shift -= 4) {
        uint8_t nibble = static_cast<uint8_t>((value >> shift) & 0xf);
        if (nibble || started || shift == 0) {
            buf[pos++] = hex[nibble];
            started = true;
        }
    }
    buf[pos] = '\0';
    WriteRaw(fd, buf);
}

void WriteUint(int fd, uint64_t value) {
    char buf[32];
    int pos = 0;
    if (value == 0) {
        buf[pos++] = '0';
    } else {
        char rev[32];
        int r = 0;
        while (value > 0 && r < 31) {
            rev[r++] = static_cast<char>('0' + (value % 10));
            value /= 10;
        }
        while (r > 0) buf[pos++] = rev[--r];
    }
    buf[pos] = '\0';
    WriteRaw(fd, buf);
}

#if defined(__ANDROID__)
struct AndroidUnwindCtx {
    int fd;
    int depth;
};

_Unwind_Reason_Code AndroidUnwindCallback(struct _Unwind_Context* context, void* arg) {
    auto* ctx = static_cast<AndroidUnwindCtx*>(arg);
    if (!ctx || ctx->depth >= 24) return _URC_END_OF_STACK;
    uintptr_t pc = _Unwind_GetIP(context);
    if (pc == 0) return _URC_NO_REASON;
    WriteRaw(ctx->fd, "  #");
    WriteUint(ctx->fd, static_cast<uint64_t>(ctx->depth++));
    WriteRaw(ctx->fd, " ");
    WriteHex(ctx->fd, pc);
    Dl_info info{};
    if (dladdr(reinterpret_cast<void*>(pc), &info)) {
        if (info.dli_fname) {
            WriteRaw(ctx->fd, " ");
            WriteRaw(ctx->fd, info.dli_fname);
        }
        if (info.dli_sname) {
            WriteRaw(ctx->fd, " (");
            WriteRaw(ctx->fd, info.dli_sname);
            WriteRaw(ctx->fd, "+");
            WriteHex(ctx->fd, pc - reinterpret_cast<uintptr_t>(info.dli_saddr));
            WriteRaw(ctx->fd, ")");
        } else if (info.dli_fbase) {
            WriteRaw(ctx->fd, " (+");
            WriteHex(ctx->fd, pc - reinterpret_cast<uintptr_t>(info.dli_fbase));
            WriteRaw(ctx->fd, ")");
        }
    }
    WriteRaw(ctx->fd, "\n");
    return _URC_NO_REASON;
}
#endif

void WriteStackTrace(int fd) {
    WriteRaw(fd, "\nStack trace:\n");
#if defined(_WIN32)
    void* frames[24] = {};
    USHORT count = CaptureStackBackTrace(0, 24, frames, nullptr);
    for (USHORT i = 0; i < count; ++i) {
        WriteRaw(fd, "  #");
        WriteUint(fd, i);
        WriteRaw(fd, " ");
        WriteHex(fd, reinterpret_cast<uintptr_t>(frames[i]));
        HMODULE mod = nullptr;
        if (GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                               reinterpret_cast<LPCSTR>(frames[i]), &mod) && mod) {
            char modName[260] = {};
            if (GetModuleFileNameA(mod, modName, sizeof(modName)) > 0) {
                const char* base = modName;
                for (const char* p = modName; *p; ++p)
                    if (*p == '\\' || *p == '/') base = p + 1;
                WriteRaw(fd, " ");
                WriteRaw(fd, base);
                WriteRaw(fd, "+");
                WriteHex(fd, reinterpret_cast<uintptr_t>(frames[i]) - reinterpret_cast<uintptr_t>(mod));
            }
        }
        WriteRaw(fd, "\n");
    }
#elif defined(__ANDROID__)
    AndroidUnwindCtx ctx{fd, 0};
    _Unwind_Backtrace(AndroidUnwindCallback, &ctx);
#elif defined(__APPLE__) || defined(__linux__)
    void* frames[24] = {};
    int count = backtrace(frames, 24);
    if (count > 0) {
        backtrace_symbols_fd(frames, count, fd);
    }
#endif
}

bool WriteCrashReportInternal(const char* kind, const char* detail, uintptr_t faultAddr) {
    auto& s = State();
    if (s.reportPath[0] == '\0') return false;
    bool expected = false;
    if (!s.writing.compare_exchange_strong(expected, true)) return false;

#ifdef _WIN32
    int fd = _open(s.reportPath, _O_WRONLY | _O_CREAT | _O_TRUNC, _S_IREAD | _S_IWRITE);
#else
    int fd = ::open(s.reportPath, O_WRONLY | O_CREAT | O_TRUNC, 0644);
#endif
    if (fd < 0) {
        s.writing.store(false);
        return false;
    }

    WriteRaw(fd, "Open Rune Crash Report\n");
    WriteRaw(fd, "======================\n");
    WriteRaw(fd, "Version: ");
    WriteRaw(fd, OpenRuneBuild::Version);
    WriteRaw(fd, " (build ");
    WriteUint(fd, static_cast<uint64_t>(OpenRuneBuild::Build));
    WriteRaw(fd, ", rules ");
    WriteUint(fd, static_cast<uint64_t>(OpenRuneBuild::GameplayRulesRevision));
    WriteRaw(fd, ")\n");
    WriteRaw(fd, "Platform: ");
    WriteRaw(fd, PlatformName());
    WriteRaw(fd, "\nGPU: ");
    WriteRaw(fd, s.gpuInfo);
    WriteRaw(fd, "\nMap: ");
    WriteRaw(fd, s.mapName);
    WriteRaw(fd, "\nCrash: ");
    WriteRaw(fd, kind ? kind : "Unknown");
    if (detail && detail[0]) {
        WriteRaw(fd, " (");
        WriteRaw(fd, detail);
        WriteRaw(fd, ")");
    }
    if (faultAddr != 0) {
        WriteRaw(fd, " at ");
        WriteHex(fd, faultAddr);
    }
    WriteRaw(fd, "\n");

    WriteStackTrace(fd);

    WriteRaw(fd, "\nRecent log lines:\n");
    uint32_t total = s.logWriteIndex.load(std::memory_order_acquire);
    uint32_t count = total < kLogSlots ? total : static_cast<uint32_t>(kLogSlots);
    uint32_t start = total >= kLogSlots ? (total - static_cast<uint32_t>(kLogSlots)) : 0;
    for (uint32_t i = 0; i < count; ++i) {
        const char* line = s.logRing[(start + i) % kLogSlots];
        if (line[0]) {
            WriteRaw(fd, "  ");
            WriteRaw(fd, line);
            WriteRaw(fd, "\n");
        }
    }

#ifdef _WIN32
    _close(fd);
    int pfd = _open(s.pendingPath, _O_WRONLY | _O_CREAT | _O_TRUNC, _S_IREAD | _S_IWRITE);
    if (pfd >= 0) { WriteRaw(pfd, "1\n"); _close(pfd); }
#else
    ::close(fd);
    int pfd = ::open(s.pendingPath, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (pfd >= 0) { WriteRaw(pfd, "1\n"); ::close(pfd); }
#endif

    s.writing.store(false);
    return true;
}

#ifdef _WIN32
LONG WINAPI WindowsExceptionHandler(EXCEPTION_POINTERS* info) {
    const char* name = "Unhandled Windows Exception";
    uintptr_t addr = 0;
    char codeBuf[32] = {};
    if (info && info->ExceptionRecord) {
        DWORD code = info->ExceptionRecord->ExceptionCode;
        addr = reinterpret_cast<uintptr_t>(info->ExceptionRecord->ExceptionAddress);
        std::snprintf(codeBuf, sizeof(codeBuf), "0x%08lX", static_cast<unsigned long>(code));
        switch (code) {
            case EXCEPTION_ACCESS_VIOLATION: name = "ACCESS_VIOLATION"; break;
            case EXCEPTION_ILLEGAL_INSTRUCTION: name = "ILLEGAL_INSTRUCTION"; break;
            case EXCEPTION_INT_DIVIDE_BY_ZERO: name = "INT_DIVIDE_BY_ZERO"; break;
            case EXCEPTION_STACK_OVERFLOW: name = "STACK_OVERFLOW"; break;
            case EXCEPTION_FLT_INVALID_OPERATION: name = "FLT_INVALID_OPERATION"; break;
            default: break;
        }
    }
    WriteCrashReportInternal(name, codeBuf, addr);
    return EXCEPTION_CONTINUE_SEARCH;
}
#else
void PosixSignalHandler(int sig, siginfo_t* info, void*) {
    const char* name = "Signal";
    switch (sig) {
        case SIGSEGV: name = "SIGSEGV (Segmentation fault)"; break;
        case SIGABRT: name = "SIGABRT (Abort)"; break;
        case SIGBUS:  name = "SIGBUS (Bus error)"; break;
        case SIGFPE:  name = "SIGFPE (Floating-point exception)"; break;
        case SIGILL:  name = "SIGILL (Illegal instruction)"; break;
        default: break;
    }
    uintptr_t addr = info ? reinterpret_cast<uintptr_t>(info->si_addr) : 0;
    WriteCrashReportInternal(name, nullptr, addr);
    std::signal(sig, SIG_DFL);
    std::raise(sig);
}
#endif

void TerminateHandler() {
    const char* detail = "std::terminate";
    try {
        if (auto ep = std::current_exception()) std::rethrow_exception(ep);
    } catch (const std::exception& e) {
        detail = e.what();
    } catch (...) {
        detail = "Unknown C++ exception";
    }
    WriteCrashReportInternal("Uncaught C++ Exception", detail, 0);
    std::abort();
}

std::string UrlEncode(const std::string& input) {
    static const char hex[] = "0123456789ABCDEF";
    std::string out;
    out.reserve(input.size() * 2);
    for (unsigned char c : input) {
        if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') ||
            c == '-' || c == '_' || c == '.' || c == '~') {
            out.push_back(static_cast<char>(c));
        } else {
            out.push_back('%');
            out.push_back(hex[c >> 4]);
            out.push_back(hex[c & 0xf]);
        }
    }
    return out;
}

} // namespace

void Install(const std::string& reportDirectory) {
    auto& s = State();
    std::error_code ec;
    std::filesystem::path dir(reportDirectory);
    if (dir.empty()) dir = std::filesystem::current_path(ec);
    std::filesystem::create_directories(dir, ec);

    {
        std::lock_guard<std::mutex> lock(s.metaMutex);
        CopyCString(s.reportDir, sizeof(s.reportDir), dir.string());
        CopyCString(s.reportPath, sizeof(s.reportPath), (dir / "last-crash.txt").string());
        CopyCString(s.pendingPath, sizeof(s.pendingPath), (dir / "last-crash-pending.flag").string());
    }

    bool expected = false;
    if (!s.installed.compare_exchange_strong(expected, true)) return;

    std::set_terminate(TerminateHandler);
#ifdef _WIN32
    SetUnhandledExceptionFilter(WindowsExceptionHandler);
#else
    struct sigaction sa{};
    sa.sa_sigaction = PosixSignalHandler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_SIGINFO | SA_RESETHAND;
    sigaction(SIGSEGV, &sa, nullptr);
    sigaction(SIGABRT, &sa, nullptr);
    sigaction(SIGBUS, &sa, nullptr);
    sigaction(SIGFPE, &sa, nullptr);
    sigaction(SIGILL, &sa, nullptr);
#endif
}

void SetGpuInfo(const std::string& gpuName, const std::string& driverInfo) {
    auto& s = State();
    std::lock_guard<std::mutex> lock(s.metaMutex);
    std::string combined = gpuName;
    if (!driverInfo.empty()) combined += " (" + driverInfo + ")";
    CopyCString(s.gpuInfo, sizeof(s.gpuInfo), combined);
}

void SetMap(const std::string& mapName) {
    auto& s = State();
    std::lock_guard<std::mutex> lock(s.metaMutex);
    CopyCString(s.mapName, sizeof(s.mapName), mapName.empty() ? "None" : mapName);
}

void RecordLog(const std::string& line) {
    if (line.empty()) return;
    auto& s = State();
    uint32_t idx = s.logWriteIndex.fetch_add(1, std::memory_order_acq_rel);
    char* slot = s.logRing[idx % kLogSlots];
    size_t n = std::min(line.size(), kLogLineMax - 1);
    for (size_t i = 0; i < n; ++i) {
        char c = line[i];
        slot[i] = (c == '\r' || c == '\n') ? ' ' : c;
    }
    slot[n] = '\0';
}

bool HasPendingCrash() {
    auto& s = State();
    if (s.pendingPath[0] == '\0') return false;
    std::error_code ec;
    return std::filesystem::exists(s.pendingPath, ec) && std::filesystem::exists(s.reportPath, ec);
}

void ClearPendingCrash() {
    auto& s = State();
    if (s.pendingPath[0] == '\0') return;
    std::error_code ec;
    std::filesystem::remove(s.pendingPath, ec);
}

bool HasCrashReport() {
    auto& s = State();
    if (s.reportPath[0] == '\0') return false;
    std::error_code ec;
    return std::filesystem::exists(s.reportPath, ec);
}

std::string ReportDirectory() {
    auto& s = State();
    std::lock_guard<std::mutex> lock(s.metaMutex);
    return s.reportDir;
}

std::string ReportFilePath() {
    auto& s = State();
    std::lock_guard<std::mutex> lock(s.metaMutex);
    return s.reportPath;
}

std::string ReadCrashReport() {
    std::string path = ReportFilePath();
    if (path.empty()) return {};
    std::ifstream in(path, std::ios::binary);
    if (!in) return {};
    std::ostringstream ss;
    ss << in.rdbuf();
    return ss.str();
}

std::string SummaryLine() {
    std::string report = ReadCrashReport();
    if (report.empty()) return "No crash report recorded yet.";
    std::istringstream ss(report);
    std::string line;
    while (std::getline(ss, line)) {
        if (line.rfind("Crash:", 0) == 0) return line;
    }
    return "Crash report saved at last-crash.txt";
}

std::string BuildGitHubIssueUrl(bool includeCrashReport) {
    auto& s = State();
    std::string gpu, map;
    {
        std::lock_guard<std::mutex> lock(s.metaMutex);
        gpu = s.gpuInfo;
        map = s.mapName;
    }

    std::string crash = includeCrashReport ? ReadCrashReport() : std::string();
    bool hasCrash = !crash.empty();

    std::string title = hasCrash
        ? (std::string("Crash report: Open Rune ") + OpenRuneBuild::Version + " (build " + std::to_string(OpenRuneBuild::Build) + ") on " + PlatformName())
        : (std::string("Bug report: Open Rune ") + OpenRuneBuild::Version + " (build " + std::to_string(OpenRuneBuild::Build) + ") on " + PlatformName());

    std::ostringstream body;
    body << "## Environment\n"
         << "- **Open Rune:** " << OpenRuneBuild::Version << " (build " << OpenRuneBuild::Build
         << ", rules " << OpenRuneBuild::GameplayRulesRevision << ")\n"
         << "- **Platform:** " << PlatformName() << "\n"
         << "- **GPU:** " << gpu << "\n"
         << "- **Map:** " << map << "\n\n"
         << "## What happened?\n"
         << "(Describe what you were doing right before the issue or crash.)\n\n";

    if (hasCrash) {
        // Keep URL safely under browser length limits (~1800 chars of raw crash text).
        if (crash.size() > 1600) {
            crash = crash.substr(0, 1600) + "\n... (truncated; attach last-crash.txt for full log)\n";
        }
        body << "## Crash Report (`last-crash.txt`)\n```\n" << crash << "\n```\n";
    }

    return std::string("https://github.com/") + OpenRuneBuild::Repository +
           "/issues/new?title=" + UrlEncode(title) +
           "&body=" + UrlEncode(body.str());
}

bool WriteTestCrashReport(const std::string& reason) {
    return WriteCrashReportInternal("Self-Test", reason.c_str(), 0);
}

} // namespace RuneCrashReporter
