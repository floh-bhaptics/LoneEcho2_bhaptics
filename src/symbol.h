#pragma once
// CSymbol64: the engine's 64-bit name hash (algorithm from https://github.com/Dualgame/echo-symbols). Case folds.
#include <cstdint>

namespace le2bh {

constexpr uint64_t symbol_table(unsigned i) {  // carry-less product of the polynomial and 2*i, low 64 bits
    uint64_t r = 0, a = 0x95AC9329AC4BC9B5ull;
    for (uint64_t b = 2ull * i; b != 0; b >>= 1, a <<= 1)
        if (b & 1) r ^= a;
    return r;
}

constexpr uint64_t symbol(const char* name) {
    uint64_t h = ~0ull;
    for (; *name; ++name) {
        const char c = (*name >= 'A' && *name <= 'Z') ? static_cast<char>(*name + 32) : *name;
        h = (h << 8) ^ symbol_table(static_cast<unsigned>(h >> 56)) ^ static_cast<unsigned char>(c);
    }
    return h;
}

// Wwise's 32-bit id of an event name (FNV-1). Case folds here too.
constexpr uint32_t sound(const char* name) {
    uint32_t h = 2166136261u;
    for (; *name; ++name) {
        const char c = (*name >= 'A' && *name <= 'Z') ? static_cast<char>(*name + 32) : *name;
        h = (h * 16777619u) ^ static_cast<unsigned char>(c);
    }
    return h;
}

static_assert(sound("play_collision") == 0x5c943eb2u);
static_assert(symbol("mpl_arena_a") == 0x576ed3f8428ebc4bull);
static_assert(symbol("delegate_Killed") == 0x271f6680354363b2ull);

}  // namespace le2bh
