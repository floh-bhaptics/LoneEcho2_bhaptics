#pragma once
#include <atomic>
#include <string>

namespace le2bh {

// The mod's bHaptics workspace. [bHaptics] in the ini overrides it.
inline constexpr const char* kAppId = "6b2ac8b9006babe7632fa1b3";
inline constexpr const char* kApiKey = "Bic6gia1Fg10Dm1VOvUa";

struct Config {
    std::string app_id = kAppId;
    std::string api_key = kApiKey;
    bool debug_log = false;
    // Read on the game's threads while the mod's thread is still loading the ini.
    std::atomic<float> hands{1.0f}, movement{1.0f}, thrusters{1.0f}, impact{1.0f}, tools{1.0f}, gun{1.0f}, damage{1.0f}, death{1.0f};
    std::atomic<bool> angle_invert{false};
    std::atomic<float> angle_offset{0.0f};
    std::atomic<bool> direct_vibration{true};
};

extern Config g_config;
void load_config(const std::wstring& ini);

}  // namespace le2bh
