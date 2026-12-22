#pragma once
// LoneEcho2_bhaptics\LoneEcho2_bhaptics.log. Writing only fills a buffer; flush() is called by the mod's own thread, so
// the game's threads never wait for the disk.
#include <string>

namespace le2bh::log {

void open(const std::wstring& path);
void set_debug(bool on);
bool debug_on();
void flush();

void info(const char* fmt, ...);
void error(const char* fmt, ...);
void debug(const char* fmt, ...);  // only with [General] DebugLog=1

}  // namespace le2bh::log
