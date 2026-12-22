#pragma once
// Turns what the hooks see into bHaptics events. All of these are called on the game's threads and return at once.
#include <cstdint>

namespace le2bh::effects {

struct Vec { float x, y, z; };
struct Pose { Vec front, top, position; };  // Wwise's AkTransform

// The game's event bus. source is a component type; the low 16 bits of ref are the actor it belongs to.
void on_event(uint64_t event, uint64_t source, uint64_t ref);
void on_kill(uint64_t cause, const char* cause_name);
void on_head(const Pose& pose);                     // the sound listener, every frame
void on_sound(uint32_t id);                         // a Wwise event is posted
void on_rumble(int hand, float level);              // 0 left, 1 right; the game's controller vibration, every frame

void tick();  // the mod's own thread, every ~10 ms

}  // namespace le2bh::effects
