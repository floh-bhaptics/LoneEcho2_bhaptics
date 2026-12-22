#include "effects.h"

#include <windows.h>

#include <algorithm>
#include <cmath>

#include "config.h"
#include "haptics.h"
#include "log.h"
#include "symbol.h"

namespace le2bh::effects {
namespace {

constexpr ULONGLONG kRumbleWaitMs = 70;    // the game's vibration for a grab or bump follows 15-35 ms after the event
constexpr int kLoopPauseMs = 0;            // playLoop's interval is the pause between two repetitions, not their distance
constexpr int kLoopMax = 150;              // 30 s with 200 ms patterns: ends a loop should a stop event ever be missed
constexpr float kDownShare = 0.75f;        // a bump moving down at least this directly (about 49 degrees) is a BumpDown
constexpr float kMinFall = 1.0f;           // m/s: slower stops may be the player crouching for real
constexpr ULONGLONG kShotMs = 150;          // trigger and shot belong together when at most this far apart (seen: 0-16 ms)
constexpr ULONGLONG kFaradayMs = 100;      // a projection that works is reported up to about 30 ms after the trigger
constexpr float kMaxOffsetY = 0.3f;        // further, and the pattern is shifted off the vest

SRWLOCK g_lock = SRWLOCK_INIT;
struct Guard {
    Guard() { AcquireSRWLockExclusive(&g_lock); }
    ~Guard() { ReleaseSRWLockExclusive(&g_lock); }
    Guard(const Guard&) = delete;
    Guard& operator=(const Guard&) = delete;
};

// Everything below is guarded by g_lock.
struct Pending {
    ULONGLONG since = 0;  // 0: none
    float angle = 0, y = 0;
    bool down = false;
};
Pending g_grab[2], g_bump;
ULONGLONG g_push_time[2], g_boost_time, g_brake_time, g_death_time, g_bump_time;
bool g_thruster[2];
int g_cutter_hand = 1;
bool g_beam = false, g_cutting = false;

struct Sample { double time; Vec p; };
Sample g_path[64];
int g_path_next = 0;
Pose g_head{};
bool g_have_head = false;
Vec g_up{0, 1, 0};      // slow average of the head's up: the way the body stands
bool g_holding[2];
ULONGLONG g_lamp_time, g_stop_time;
uint16_t g_player = 0xffff;                  // the player's actor in the current level
ULONGLONG g_trigger_time, g_fired_time, g_damage_time, g_spore_time, g_cyst_time;
int g_gun_hand = 1;
ULONGLONG g_select_time[2], g_faraday[2];    // g_faraday: trigger pulled, waiting for the projection. 0: none
const char* g_tool_loop[2] = {};             // scanner or mage hand in use

double seconds() {
    static const double period = [] { LARGE_INTEGER f; QueryPerformanceFrequency(&f); return 1.0 / static_cast<double>(f.QuadPart); }();
    LARGE_INTEGER t;
    QueryPerformanceCounter(&t);
    return static_cast<double>(t.QuadPart) * period;
}

float dot(const Vec& a, const Vec& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

Vec cross(const Vec& a, const Vec& b) { return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x}; }

bool normalize(Vec& v) {
    const float n = std::sqrt(dot(v, v));
    if (n < 0.2f) return false;
    v = {v.x / n, v.y / n, v.z / n};
    return true;
}

// The body's axes: upright, turned the way the head looks. Not the head's own axes: looking down while sinking to the
// floor would make that a bump from the front.
void body_axes(Vec& right, Vec& up, Vec& front) {
    up = g_up;
    if (!normalize(up) || up.y > 0.7f) up = {0, 1, 0};
    right = cross(g_head.top, g_head.front);
    const float lean = dot(right, up);
    right = {right.x - lean * up.x, right.y - lean * up.y, right.z - lean * up.z};
    if (!normalize(right)) right = cross(g_head.top, g_head.front);
    front = cross(right, up);
}

const char* by_hand(int hand, const char* left, const char* right) { return hand == 0 ? left : right; }

bool cooldown(ULONGLONG& last, ULONGLONG ms) {
    const ULONGLONG now = GetTickCount64();
    if (last != 0 && now - last < ms) return false;
    last = now;
    return true;
}

// The game's vibration goes from about 0.03 (a careful touch) to 1. Lifted, so that light grabs are still felt.
float from_rumble(float level) { return std::clamp(0.25f + 0.75f * std::sqrt(level), 0.25f, 1.0f); }

// Where a bump hit the body: the way the head was moving just before it. bHaptics turns counter-clockwise: 90 is left.
void bump_direction(Pending& bump) {
    float &angle = bump.angle, &y = bump.y;
    angle = y = 0;
    bump.down = false;
    if (!g_have_head) return;
    const double now = seconds();
    const Sample *newest = nullptr, *oldest = nullptr;
    for (const Sample& s : g_path) {
        const double age = now - s.time;
        if (s.time == 0 || age < 0.02 || age > 0.20) continue;
        if (!newest || s.time > newest->time) newest = &s;
        if (!oldest || s.time < oldest->time) oldest = &s;
    }
    if (!newest || newest->time - oldest->time < 0.03) return;
    const float dt = static_cast<float>(newest->time - oldest->time);
    const Vec v{(newest->p.x - oldest->p.x) / dt, (newest->p.y - oldest->p.y) / dt, (newest->p.z - oldest->p.z) / dt};
    const float speed = std::sqrt(dot(v, v));
    Vec r, t, f;
    body_axes(r, t, f);
    const float right = dot(v, r), front = dot(v, f), up = dot(v, t);
    log::debug("bump: speed %.2f m/s, right %.2f, front %.2f, up %.2f", speed, right, front, up);
    if (speed < 0.15f || speed > 40.0f) return;  // standing still, or a teleport / level change
    if (up < -kDownShare * speed) {
        bump.down = true;
        return;
    }
    y = std::clamp(0.5f * up / speed, -kMaxOffsetY, kMaxOffsetY);
    if (std::sqrt(right * right + front * front) < 0.1f * speed) return;  // straight up or down: no side
    angle = std::atan2(-right, front) * 57.29578f;
    if (g_config.angle_invert) angle = -angle;
    angle = std::fmod(angle + g_config.angle_offset + 720.0f, 360.0f);
}

// The game reports most bumps, but only some of those onto the feet. So a fall that ends at once, with both hands free, is a
// BumpDown too.
void find_missed_bump() {
    const double now = seconds();
    const Sample *s[3] = {};  // the newest, one ~40 ms old, one ~90 ms old
    for (const Sample& p : g_path) {
        const double age = now - p.time;
        if (p.time == 0 || age > 0.11) continue;
        if (!s[0] || p.time > s[0]->time) s[0] = &p;
        if (age >= 0.035 && (!s[1] || p.time > s[1]->time)) s[1] = &p;
        if (age >= 0.085 && (!s[2] || p.time > s[2]->time)) s[2] = &p;
    }
    if (!s[0] || !s[1] || !s[2] || s[1] == s[2] || s[0] == s[1]) return;
    const auto velocity = [](const Sample& a, const Sample& b) {
        const float dt = static_cast<float>(b.time - a.time);
        return Vec{(b.p.x - a.p.x) / dt, (b.p.y - a.p.y) / dt, (b.p.z - a.p.z) / dt};
    };
    const Vec before = velocity(*s[2], *s[1]), after = velocity(*s[1], *s[0]);
    const float fast = std::sqrt(dot(before, before));
    if (fast < kMinFall || fast > 20.0f || dot(before, after) > 0.3f * fast * fast) return;
    if (g_holding[0] || g_holding[1]) return;
    if (g_bump_time != 0 && GetTickCount64() - g_bump_time < 250) return;
    Vec r, u, f;
    body_axes(r, u, f);
    if (dot(before, u) > -kDownShare * fast) return;
    if (!cooldown(g_stop_time, 500)) return;
    log::debug("unreported landing: speed %.2f m/s, up %.2f", fast, dot(before, u));
    g_bump_time = GetTickCount64();  // should the game report it after all, it isn't played twice
    haptics::play("BumpDown", std::clamp(0.5f * fast, 0.4f, 1.0f) * g_config.impact);
}

void play_grab(int hand, float intensity) {
    g_grab[hand].since = 0;
    haptics::play(by_hand(hand, "Grab_L", "Grab_R"), intensity * g_config.hands);
}

void play_bump(float intensity) {
    g_bump.since = 0;
    if (g_bump.down) haptics::play("BumpDown", intensity * g_config.impact);
    else haptics::play("Bump", intensity * g_config.impact, 1.0f, g_bump.angle, g_bump.y);
}

void push(int hand) {
    if (cooldown(g_push_time[hand], 100)) haptics::play(by_hand(hand, "PushOff_L", "PushOff_R"), 0.7f * g_config.movement);
}

void thruster(int hand, bool on) {
    const char* name = by_hand(hand, "Thruster_L", "Thruster_R");
    if (on && !g_thruster[hand]) haptics::play_loop(name, 0.6f * g_config.thrusters, kLoopPauseMs, kLoopMax);
    if (!on && g_thruster[hand]) haptics::stop(name);
    g_thruster[hand] = on;
}

void cutter(bool beam, bool cutting) {
    const char* beam_name = by_hand(g_cutter_hand, "CutterBeam_L", "CutterBeam_R");
    const char* cut_name = by_hand(g_cutter_hand, "CutterCut_L", "CutterCut_R");
    cutting = cutting && beam;
    if (beam && !g_beam) haptics::play_loop(beam_name, 0.5f * g_config.tools, kLoopPauseMs, kLoopMax);
    if (!beam && g_beam) haptics::stop(beam_name);
    if (cutting && !g_cutting) haptics::play_loop(cut_name, 0.9f * g_config.tools, kLoopPauseMs, kLoopMax);
    if (!cutting && g_cutting) haptics::stop(cut_name);
    g_beam = beam;
    g_cutting = cutting;
}

// Tools that work for as long as the trigger is held.
void tool_loop(int hand, const char* name, float intensity) {
    if (g_tool_loop[hand] == name) return;
    if (g_tool_loop[hand] != nullptr) haptics::stop(g_tool_loop[hand]);
    if (name != nullptr) haptics::play_loop(name, intensity * g_config.tools, kLoopPauseMs, kLoopMax);
    g_tool_loop[hand] = name;
}

// Full strength when something is projected, weak when there is nothing to project onto.
void play_faraday(int hand, bool projected) {
    g_faraday[hand] = 0;
    haptics::play(by_hand(hand, "Faraday_L", "Faraday_R"), (projected ? 1.0f : 0.4f) * g_config.tools);
}

void tool(int hand, bool on, uint64_t source) {
    tool_loop(hand, nullptr, 0);
    g_faraday[hand] = 0;
    if (source == symbol("R16CutterTool")) {
        cutter(false, false);
        if (on) g_cutter_hand = hand;
    }
    haptics::play(on ? by_hand(hand, "ToolEquip_L", "ToolEquip_R") : by_hand(hand, "ToolUnequip_L", "ToolUnequip_R"),
                  0.7f * g_config.tools);
}

// The gun reports the shot, the cure gun tool the hand, in either order. Enemies may have guns too, but no trigger.
void shot() {
    const ULONGLONG now = GetTickCount64();
    if (g_trigger_time == 0 || g_fired_time == 0 || now - g_trigger_time > kShotMs || now - g_fired_time > kShotMs) return;
    g_trigger_time = g_fired_time = 0;
    haptics::play(by_hand(g_gun_hand, "GunShot_L", "GunShot_R"), 1.0f * g_config.gun);
}

// The trigger of the tool in this hand. The cutter has its own events.
void trigger(int hand, bool pressed, uint64_t source) {
    if (!pressed) {
        tool_loop(hand, nullptr, 0);
        return;
    }
    switch (source) {
        case symbol("R16CureGunTool"):
            g_gun_hand = hand;
            g_trigger_time = GetTickCount64();
            shot();
            break;
        case symbol("R16FaradayProjector"): g_faraday[hand] = GetTickCount64(); break;
        case symbol("R16IOScanner"): tool_loop(hand, by_hand(hand, "Scanner_L", "Scanner_R"), 0.6f); break;
        case symbol("R16Magehand"): tool_loop(hand, by_hand(hand, "MageHand_L", "MageHand_R"), 0.7f); break;
        default: break;
    }
}

void silence() {
    g_beam = g_cutting = g_thruster[0] = g_thruster[1] = false;
    g_tool_loop[0] = g_tool_loop[1] = nullptr;
    g_faraday[0] = g_faraday[1] = 0;
    g_grab[0].since = g_grab[1].since = g_bump.since = 0;
    g_stop_time = GetTickCount64();  // the pause stops the player at once: no bump
    haptics::stop_all();
}

}  // namespace

void on_event(uint64_t event, uint64_t source, uint64_t ref) {
    switch (event) {
        case symbol("event_sound_hand_grab_left"): { Guard g; g_holding[0] = true; g_grab[0].since = GetTickCount64(); break; }
        case symbol("event_sound_hand_grab_right"): { Guard g; g_holding[1] = true; g_grab[1].since = GetTickCount64(); break; }
        case symbol("event_sound_hand_open_left"): { Guard g; g_holding[0] = false; break; }
        case symbol("event_sound_hand_open_right"): { Guard g; g_holding[1] = false; break; }
        // Letting go while pulling or pushing yourself along; a plain release only fires event_sound_hand_open_*.
        case symbol("event_sound_hand_push_left"):
        case symbol("event_sound_hand_push_sync_grab_char_left"): { Guard g; push(0); break; }
        case symbol("event_sound_hand_push_right"):
        case symbol("event_sound_hand_push_sync_grab_char_right"): { Guard g; push(1); break; }
        case symbol("event_sound_player_collision"): {
            Guard g;
            if (!cooldown(g_bump_time, 100)) break;
            bump_direction(g_bump);
            g_bump.since = GetTickCount64();
            break;
        }
        case symbol("IronManStartLeftEvent"): { Guard g; thruster(0, true); break; }
        case symbol("IronManStopLeftEvent"): { Guard g; thruster(0, false); break; }
        case symbol("IronManStartRightEvent"): { Guard g; thruster(1, true); break; }
        case symbol("IronManStopRightEvent"): { Guard g; thruster(1, false); break; }
        // Fingers move all the time, and only the player's are reported: this tells which actor is the player.
        case symbol("event_sound_finger_left_down"):
        case symbol("event_sound_finger_left_up"):
        case symbol("event_sound_finger_right_down"):
        case symbol("event_sound_finger_right_up"):
        case symbol("event_sound_thumb_left_down"):
        case symbol("event_sound_thumb_left_up"):
        case symbol("event_sound_thumb_right_down"):
        case symbol("event_sound_thumb_right_up"): {
            Guard g;
            if (static_cast<uint16_t>(ref) != 0xffff) g_player = static_cast<uint16_t>(ref);
            break;
        }
        case symbol("delegate_InputPressedLeft"): { Guard g; trigger(0, true, source); break; }
        case symbol("delegate_InputPressedRight"): { Guard g; trigger(1, true, source); break; }
        case symbol("delegate_InputReleasedLeft"): { Guard g; trigger(0, false, source); break; }
        case symbol("delegate_InputReleasedRight"): { Guard g; trigger(1, false, source); break; }
        case symbol("delegate_FaradayProjectorOn"): {  // also comes from the target
            if (source != symbol("R16FaradayProjector")) break;
            Guard g;
            for (int hand = 0; hand < 2; ++hand)
                if (g_faraday[hand] != 0) play_faraday(hand, true);
            break;
        }
        // The button on the wrist: opens the tool wheel, or takes the tool out when there is only one. Every button in the
        // game has this event; the two on the wrists have no name we know, only these numbers.
        case symbol("delegate_OnPressStarted"): {
            const int hand = source == 0xc6f16c4e518f8f40u ? 0 : source == 0x8c868de496fdf07au ? 1 : -1;
            if (hand < 0) break;
            Guard g;
            if (cooldown(g_select_time[hand], 200))
                haptics::play(by_hand(hand, "ToolSelect_L", "ToolSelect_R"), 0.8f * g_config.tools);
            break;
        }
        case symbol("delegate_Fired"): {  // also comes from each bullet
            if (source != symbol("R16Gun")) break;
            Guard g;
            g_fired_time = GetTickCount64();
            shot();
            break;
        }
        // Spores of a burst cyst. The game reports a normal damage with it, which must not play as well.
        case symbol("SporeDamage"): {
            Guard g;
            if (cooldown(g_spore_time, 300)) haptics::play("SporeDamage", 1.0f * g_config.damage);
            g_damage_time = GetTickCount64();
            break;
        }
        // Everything that can break has this. Touching biomass: about every 190 ms for as long as it lasts.
        case symbol("delegate_OnDamaged"): {
            if (source != symbol("R16Damageable")) break;
            Guard g;
            if (static_cast<uint16_t>(ref) != g_player || g_player == 0xffff) break;
            if (cooldown(g_damage_time, 120)) haptics::play("Damage", 0.8f * g_config.damage);
            break;
        }
        case symbol("delegate_OnCystPushedPlayer"): {
            Guard g;
            if (cooldown(g_cyst_time, 300)) haptics::play("CystBurst", 1.0f * g_config.damage);
            break;
        }
        // Both the event and its sound, whichever comes first.
        case symbol("delegate_BoostOn"):
        case symbol("event_sound_player_boost"): {
            Guard g;
            if (cooldown(g_boost_time, 300)) haptics::play("Boost", 1.0f * g_config.movement);
            break;
        }
        case symbol("event_sound_player_brake"): {
            Guard g;
            if (cooldown(g_brake_time, 300)) haptics::play("Brake", 0.8f * g_config.movement);
            break;
        }
        case symbol("delegate_ToolActivatedLeft"): { Guard g; tool(0, true, source); break; }
        case symbol("delegate_ToolActivatedRight"): { Guard g; tool(1, true, source); break; }
        case symbol("delegate_ToolDeactivatedLeft"): { Guard g; tool(0, false, source); break; }
        case symbol("delegate_ToolDeactivatedRight"): { Guard g; tool(1, false, source); break; }
        case symbol("event_sound_cutter_beam_start"): { Guard g; cutter(true, false); break; }
        case symbol("event_sound_cutter_beam_stop"): { Guard g; cutter(false, false); break; }
        case symbol("CutterFireStart"): { Guard g; cutter(true, true); break; }
        case symbol("CutterFireStop"): { Guard g; cutter(g_beam, false); break; }
        case symbol("delegate_AllCellsCut"): {
            Guard g;
            if (g_beam) haptics::play(by_hand(g_cutter_hand, "CutDone_L", "CutDone_R"), 1.0f * g_config.tools);
            break;
        }
        case symbol("pause_ready"):
        case symbol("MenuQuit"): { Guard g; silence(); break; }
        default: break;
    }
}

void on_kill(uint64_t cause, const char* cause_name) {
    log::info("player killed, cause %016llx %s", static_cast<unsigned long long>(cause), cause_name);
    Guard g;
    if (!cooldown(g_death_time, 2000)) return;
    silence();
    haptics::play("Death", 1.0f * g_config.death);
}

void on_head(const Pose& pose) {
    Guard g;
    g_head = pose;
    g_have_head = true;
    g_path[g_path_next] = {seconds(), pose.position};
    g_path_next = (g_path_next + 1) % 64;
    constexpr float k = 0.0005f;  // about 20 s at 90 frames per second
    g_up = {g_up.x + k * (pose.top.x - g_up.x), g_up.y + k * (pose.top.y - g_up.y), g_up.z + k * (pose.top.z - g_up.z)};
    find_missed_bump();
}

// The headlamp's switch has no event with a name we know, only its sounds. In the log these two take turns: one is on, the
// other off.
void on_sound(uint32_t id) {
    if (id != 0x747f2d41u && id != 0x3ebb97deu) return;
    Guard g;
    if (cooldown(g_lamp_time, 100)) haptics::play("LampTrigger", 1.0f * g_config.tools);
}

void on_rumble(int hand, float level) {
    if (level < 0.01f) return;
    Guard g;
    if (g_grab[hand].since != 0) play_grab(hand, from_rumble(level));
    if (g_bump.since != 0) play_bump(from_rumble(level));
}

void tick() {
    Guard g;
    const ULONGLONG now = GetTickCount64();
    for (int hand = 0; hand < 2; ++hand)
        if (g_grab[hand].since != 0 && now - g_grab[hand].since > kRumbleWaitMs) play_grab(hand, 0.4f);
    for (int hand = 0; hand < 2; ++hand)
        if (g_faraday[hand] != 0 && now - g_faraday[hand] > kFaradayMs) play_faraday(hand, false);
    if (g_bump.since != 0 && now - g_bump.since > kRumbleWaitMs) play_bump(0.4f);
}

}  // namespace le2bh::effects
