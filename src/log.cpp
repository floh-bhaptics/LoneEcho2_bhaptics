#include "log.h"

#include <windows.h>

#include <atomic>
#include <cstdarg>
#include <cstdio>
#include <share.h>

namespace le2bh::log {
namespace {

constexpr long kMaxBytes = 60 * 1024 * 1024;
FILE* g_file = nullptr;
SRWLOCK g_lock = SRWLOCK_INIT;
std::atomic<bool> g_debug{true};  // until the ini is read: start-up is always logged in full
ULONGLONG g_start = 0;

void write(const char* level, const char* fmt, va_list args) {
    if (!g_file) return;
    AcquireSRWLockExclusive(&g_lock);
    if (ftell(g_file) < kMaxBytes) {
        fprintf(g_file, "%.3f\t%s\t", (GetTickCount64() - g_start) / 1000.0, level);
        vfprintf(g_file, fmt, args);
        fputc('\n', g_file);
    }
    ReleaseSRWLockExclusive(&g_lock);
}

}  // namespace

void open(const std::wstring& path) {
    g_start = GetTickCount64();
    g_file = _wfsopen(path.c_str(), L"w", _SH_DENYWR);
    if (g_file) setvbuf(g_file, nullptr, _IOFBF, 1 << 16);
}

void set_debug(bool on) { g_debug = on; }
bool debug_on() { return g_debug; }

void flush() {
    if (!g_file) return;
    AcquireSRWLockExclusive(&g_lock);
    fflush(g_file);
    ReleaseSRWLockExclusive(&g_lock);
}

#define LE2BH_WRITE(level) va_list args; va_start(args, fmt); write(level, fmt, args); va_end(args)
void info(const char* fmt, ...) { LE2BH_WRITE("INFO"); }
void error(const char* fmt, ...) { LE2BH_WRITE("ERROR"); }
void debug(const char* fmt, ...) {
    if (!g_debug) return;
    LE2BH_WRITE("DEBUG");
}

}  // namespace le2bh::log
