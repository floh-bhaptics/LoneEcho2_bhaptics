#pragma once
#include <atomic>
#include <string>

namespace le2bh {

// The mod's bHaptics workspace. Fill these in for a release; [bHaptics] in the ini overrides them.
inline constexpr const char* kAppId = "";
inline constexpr const char* kApiKey = "";

struct Config {
    std::string app_id = kAppId;
    std::string api_key = kApiKey;
    bool debug_log = false;
    // Read on the game's threads while the mod's thread is still loading the ini.
    std::atomic<float> hands{1.0f}, movement{1.0f}, thrusters{1.0f}, impact{1.0f}, tools{1.0f}, death{1.0f};
    std::atomic<bool> angle_invert{false};
    std::atomic<float> angle_offset{0.0f};
    std::atomic<bool> direct_vibration{false};
};

extern Config g_config;
void load_config(const std::wstring& ini);

}  // namespace le2bh
