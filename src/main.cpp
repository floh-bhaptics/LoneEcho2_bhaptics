// LoneEcho2_bhaptics: bHaptics support for Lone Echo II (PC VR).
//
// Built as winmm.dll next to loneecho2.exe: the game imports winmm, so Windows loads this copy first. Every winmm call goes
// straight on to the real DLL in System32 (stubs.asm).
//
// This file finds the game's functions and hooks them; effects.cpp decides what to play. Every hooked call goes on to the
// original unchanged. No fixed addresses: Wwise functions come from the exe's export table, the game's functions from the
// symbol names compiled into the exe, so a different build should work too. What isn't found is logged and left out.
//
// The winmm pass-through and the GetProcAddress import hook are based on kotorvr/le2-mod-engine (MIT), the hooks use
// MinHook (BSD 2-clause).
#include <windows.h>

#include <atomic>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

#include <minhook/include/MinHook.h>

#include "config.h"
#include "effects.h"
#include "haptics.h"
#include "log.h"
#include "symbol.h"
#include "version.h"

using namespace le2bh;

// ------------------------------------------------------------------ winmm pass-through
struct WinmmName { const char* name; WORD ordinal; };
static const WinmmName k_winmm[] = {
#include "winmm_names.inc"
};
extern "C" { void* le2_winmm_real[sizeof(k_winmm) / sizeof(k_winmm[0])]; }  // used by stubs.asm

static void ResolveRealWinmm()
{
    wchar_t path[MAX_PATH];
    GetSystemDirectoryW(path, MAX_PATH);
    wcscat_s(path, L"\\winmm.dll");
    HMODULE real = LoadLibraryW(path);
    for (size_t i = 0; real != nullptr && i < sizeof(k_winmm) / sizeof(k_winmm[0]); ++i)
        le2_winmm_real[i] = (void*)GetProcAddress(real, k_winmm[i].name ? k_winmm[i].name
                                                                        : MAKEINTRESOURCEA(k_winmm[i].ordinal));
}

// ------------------------------------------------------------------ exe image
static uint8_t* g_exe;
static uint32_t g_exeSize;
static IMAGE_NT_HEADERS64* g_nt;

static uint32_t Rva(const void* p) { return (uint32_t)((const uint8_t*)p - g_exe); }

template <typename F>
static void ForSections(bool code, F f)
{
    auto* s = IMAGE_FIRST_SECTION(g_nt);
    for (int i = 0; i < g_nt->FileHeader.NumberOfSections; ++i)
    {
        const bool isCode = (s[i].Characteristics & IMAGE_SCN_MEM_EXECUTE) != 0;
        const uint32_t size = s[i].Misc.VirtualSize;
        if (isCode == code && (s[i].Characteristics & IMAGE_SCN_MEM_READ) && size > 64)
            f(g_exe + s[i].VirtualAddress, size, s[i]);
    }
}

// The game compiles every symbol name in as {uint64 hash, "OlPrEfIx", name}.
struct Symbol { uint64_t hash; const char* name; };
static const int kMaxSymbols = 65536;
static Symbol* g_symbols;
static int g_symbolCount;

static int CompareSymbols(const void* a, const void* b)
{
    uint64_t x = ((const Symbol*)a)->hash, y = ((const Symbol*)b)->hash;
    return x < y ? -1 : x > y ? 1 : 0;
}

static void ReadSymbols()
{
    g_symbols = (Symbol*)calloc(kMaxSymbols, sizeof(Symbol));
    if (g_symbols == nullptr)
        return;
    ForSections(false, [](uint8_t* p, uint32_t size, const IMAGE_SECTION_HEADER& s) {
        if (memcmp(s.Name, ".rdata", 6) != 0 && memcmp(s.Name, ".data", 5) != 0)
            return;
        for (uint32_t i = 8; i + 24 < size && g_symbolCount < kMaxSymbols; i += 8)
            if (memcmp(p + i, "OlPrEfIx", 8) == 0 && p[i + 8] >= 0x20 && p[i + 8] < 0x7f)
                g_symbols[g_symbolCount++] = { *(uint64_t*)(p + i - 8), (const char*)p + i + 8 };
    });
    qsort(g_symbols, g_symbolCount, sizeof(Symbol), CompareSymbols);
}

static const char* NameOf(uint64_t hash)
{
    int lo = 0, hi = g_symbolCount - 1;
    while (lo <= hi)
    {
        int mid = (lo + hi) / 2;
        if (g_symbols[mid].hash == hash)
            return g_symbols[mid].name;
        if (g_symbols[mid].hash < hash)
            lo = mid + 1;
        else
            hi = mid - 1;
    }
    return "?";
}

// First `lea r64, [rip+x]` in the code that produces an address in [from, to]; `next` continues after an earlier hit.
static uint8_t* FindLea(const uint8_t* from, const uint8_t* to, const uint8_t* next = nullptr)
{
    uint8_t* found = nullptr;
    ForSections(true, [&](uint8_t* p, uint32_t size, const IMAGE_SECTION_HEADER&) {
        for (uint32_t i = 0; found == nullptr && i + 7 < size; ++i)
        {
            uint8_t* at = p + i;
            if (at <= next || (at[0] != 0x48 && at[0] != 0x4C) || at[1] != 0x8D || (at[2] & 0xC7) != 0x05)
                continue;
            const uint8_t* target = at + 7 + *(int32_t*)(at + 3);
            if (target >= from && target <= to)
                found = at;
        }
    });
    return found;
}

static uint8_t* FunctionStart(uint8_t* at);

// The function called right after the code loads this symbol: the game's "fire event" function.
static uint8_t* CallAfterSymbol(const char* symbol)
{
    for (int i = 0; i < g_symbolCount; ++i)
    {
        if (strcmp(g_symbols[i].name, symbol) != 0)
            continue;
        const uint8_t* hash = (const uint8_t*)g_symbols[i].name - 16;
        uint8_t* lea = nullptr;
        while ((lea = FindLea(hash, hash + 7, lea)) != nullptr)
            for (uint8_t* c = lea + 7; c < lea + 90; ++c)
            {
                if (c[0] != 0xE8)
                    continue;
                uint8_t* target = c + 5 + *(int32_t*)(c + 1);
                if (target > g_exe && target < g_exe + g_exeSize && FunctionStart(target) == target)
                    return target;
            }
    }
    return nullptr;
}

// Start of the function around `at`, following chained unwind info (the compiler splits functions into chunks).
static uint8_t* FunctionStart(uint8_t* at)
{
    DWORD64 base = 0;
    PRUNTIME_FUNCTION f = RtlLookupFunctionEntry((DWORD64)at, &base, nullptr);
    for (int depth = 0; f != nullptr && depth < 16; ++depth)
    {
        const uint8_t* info = (const uint8_t*)base + f->UnwindData;
        if (((info[0] >> 3) & 4) == 0)
            return (uint8_t*)base + f->BeginAddress;
        f = (PRUNTIME_FUNCTION)(info + 4 + 2 * ((info[2] + 1) & ~1));
    }
    return nullptr;
}

static uint8_t* FindFunctionWithText(const char* text)
{
    const size_t len = strlen(text);
    uint8_t* result = nullptr;
    ForSections(false, [&](uint8_t* p, uint32_t size, const IMAGE_SECTION_HEADER& s) {
        if (memcmp(s.Name, ".rdata", 6) != 0)
            return;
        for (uint32_t i = 0; result == nullptr && i + len < size; ++i)
            if (p[i] == (uint8_t)text[0] && memcmp(p + i, text, len) == 0)
                if (uint8_t* lea = FindLea(p + i, p + i))
                    result = FunctionStart(lea);
    });
    return result;
}

// ------------------------------------------------------------------ the game's event bus and the kill function
// Reached through stubs.asm, which saves every volatile register around these.
struct Regs { uint64_t rcx, rdx, r8, r9; };

extern "C" {
void le2_stub_event_a();
void le2_stub_event_b();
void le2_stub_kill();
void* le2_original_event_a = nullptr;
void* le2_original_event_b = nullptr;
void* le2_original_kill = nullptr;
}

// [General] DebugLog=1: every event, except the ones that fire all the time, at most once per 200 ms.
static void LogEvent(const Regs* r)
{
    switch (r->rdx)
    {
    case ~0ull:
    case symbol("delegate_InteractModified"):
    case symbol("delegate_InteractChanged"):
    case symbol("delegate_Rising"):
    case symbol("delegate_Lowering"):
    case symbol("delegate_OnVisible"):
    case symbol("delegate_OnInvisible"):
    case symbol("delegate_PathReadyToUse"):
    case symbol("evt_cube_sat_home_position_reached"):
        return;
    }
    static std::atomic<uint64_t> last[4096];  // key in the high 40 bits, time / 64 ms in the low 24; races only cost a line
    const uint64_t h = (r->rdx ^ (r->r9 * 31)) * 0x9E3779B97F4A7C15ull;
    const uint64_t now = (GetTickCount64() >> 6) & 0xFFFFFF, key = h & ~0xFFFFFFull;
    std::atomic<uint64_t>& slot = last[h >> 52];
    const uint64_t old = slot.load(std::memory_order_relaxed);
    if ((old & ~0xFFFFFFull) == key && ((now - old) & 0xFFFFFF) < 3)
        return;
    slot.store(key | now, std::memory_order_relaxed);
    log::debug("event %s %016llx ref=%llx from=%s %llx", NameOf(r->rdx), (unsigned long long)r->rdx,
               (unsigned long long)r->r8, NameOf(r->r9), (unsigned long long)r->r9);
}

extern "C" void le2_on_event_a(const Regs* r, const uint64_t*)
{
    if (log::debug_on())
        LogEvent(r);
    effects::on_event(r->rdx, r->r9);
}

extern "C" void le2_on_event_b(const Regs* r, const uint64_t* stack) { le2_on_event_a(r, stack); }

extern "C" void le2_on_kill(const Regs* r, const uint64_t*) { effects::on_kill(r->r8, NameOf(r->r8)); }

// ------------------------------------------------------------------ Wwise: sounds, and where the head is
typedef int (*SetPositionFn)(uint64_t, const effects::Pose*);
typedef uint32_t (*PostEventFn)(uint32_t, uint64_t, uint32_t, void*, void*, uint32_t, void*, uint32_t);
typedef int (*SetDefaultListenersFn)(const uint64_t*, uint32_t);
static SetPositionFn o_setPosition;
static PostEventFn o_postEvent;
static SetDefaultListenersFn o_setDefaultListeners;
static std::atomic<uint64_t> g_listener{~0ull};

// Only for the log: where each emitter is. Direct-mapped by object id; the game numbers them from 0 to about 1100.
struct Emitter { uint64_t object; effects::Vec position; };
static Emitter g_emitters[4096];
static effects::Pose g_ear;
static SRWLOCK g_emitterLock = SRWLOCK_INIT;

static int SetPosition(uint64_t object, const effects::Pose* pose)
{
    if (pose != nullptr && log::debug_on())
    {
        AcquireSRWLockExclusive(&g_emitterLock);
        g_emitters[object % 4096] = { object + 1, pose->position };
        if (object == g_listener.load(std::memory_order_relaxed))
            g_ear = *pose;
        ReleaseSRWLockExclusive(&g_emitterLock);
    }
    if (pose != nullptr && object == g_listener.load(std::memory_order_relaxed))
        effects::on_head(*pose);
    return o_setPosition(object, pose);
}

static void LogSound(uint32_t id, uint64_t object)
{
    AcquireSRWLockShared(&g_emitterLock);
    const Emitter e = g_emitters[object % 4096];
    const effects::Pose h = g_ear;
    ReleaseSRWLockShared(&g_emitterLock);
    if (e.object != object + 1)
    {
        log::debug("sound %08x on %llx", id, (unsigned long long)object);
        return;
    }
    const effects::Vec d{e.position.x - h.position.x, e.position.y - h.position.y, e.position.z - h.position.z};
    const effects::Vec r{h.top.y * h.front.z - h.top.z * h.front.y, h.top.z * h.front.x - h.top.x * h.front.z,
                         h.top.x * h.front.y - h.top.y * h.front.x};
    log::debug("sound %08x on %llx: right %.2f, up %.2f, front %.2f", id, (unsigned long long)object,
               d.x * r.x + d.y * r.y + d.z * r.z, d.x * h.top.x + d.y * h.top.y + d.z * h.top.z,
               d.x * h.front.x + d.y * h.front.y + d.z * h.front.z);
}

static uint32_t PostEvent(uint32_t id, uint64_t object, uint32_t flags, void* callback, void* cookie, uint32_t count,
                          void* sources, uint32_t playing)
{
    if (log::debug_on())
        LogSound(id, object);
    effects::on_sound(id);
    return o_postEvent(id, object, flags, callback, cookie, count, sources, playing);
}

static int SetDefaultListeners(const uint64_t* objects, uint32_t count)
{
    if (objects != nullptr && count > 0 && g_listener.exchange(objects[0]) != objects[0])
        log::info("sound listener: %llx", (unsigned long long)objects[0]);
    return o_setDefaultListeners(objects, count);
}

// ------------------------------------------------------------------ Oculus runtime
struct HapticsBuffer { const uint8_t* samples; int count; int mode; };
typedef int (*SubmitFn)(void*, int, const HapticsBuffer*);
typedef int (*VibrateFn)(void*, int, float, float);
typedef int (*SessionStatusFn)(void*, uint8_t*);
typedef int (*InputStateFn)(void*, int, uint8_t*);
typedef FARPROC(WINAPI* GetProcAddressFn)(HMODULE, LPCSTR);
static SubmitFn o_submit;
static VibrateFn o_vibrate;
static SessionStatusFn o_sessionStatus;
static InputStateFn o_inputState;
static GetProcAddressFn o_getProcAddress;

// Controller types: 1 left Touch, 2 right Touch.
static int SubmitVibration(void* session, int type, const HapticsBuffer* b)
{
    float level = 0;
    if (b != nullptr && b->samples != nullptr && b->count > 0 && b->count <= 1024)
    {
        for (int i = 0; i < b->count; ++i)
            level += b->samples[i];
        level /= 255.0f * b->count;
    }
    if (type == 1 || type == 2)
    {
        effects::on_rumble(type - 1, level);
        // [Controller] DirectVibration=1: the game streams sample buffers, which can keep playing late on a Quest. This
        // sends the same strength as a plain on/off vibration instead (idea: le2-mod-engine).
        if (g_config.direct_vibration && o_vibrate != nullptr)
        {
            static float s_last[2];
            static ULONGLONG s_sent[2];
            const int h = type - 1;
            const ULONGLONG now = GetTickCount64();
            const float change = level > s_last[h] ? level - s_last[h] : s_last[h] - level;
            if (change > 0.02f || (level < 0.01f && s_last[h] != 0) || (level >= 0.01f && now - s_sent[h] > 500))
            {
                const float a = level < 0.01f ? 0.0f : level;
                o_vibrate(session, type, a > 0 ? 1.0f : 0.0f, a);
                s_last[h] = a;
                s_sent[h] = now;
            }
            return 0;
        }
    }
    return o_submit(session, type, b);
}

static int SetVibration(void* session, int type, float frequency, float amplitude)
{
    if (type == 1 || type == 2)
        effects::on_rumble(type - 1, amplitude);
    return o_vibrate(session, type, frequency, amplitude);
}

// Only watched for the log: why the game opens its menu by itself.
static int SessionStatus(void* session, uint8_t* status)
{
    const int result = o_sessionStatus(session, status);
    static std::atomic<int> s_last{-1};
    if (result >= 0 && status != nullptr)
    {
        const int now = (status[0] != 0) | (status[2] != 0) << 1 | (status[6] != 0) << 2 | (status[7] != 0) << 3;
        if (s_last.exchange(now) != now)
            log::info("headset: visible %d, worn %d, game has focus %d, overlay open %d", now & 1, now >> 1 & 1,
                      now >> 2 & 1, now >> 3 & 1);
    }
    return result;
}

static int InputState(void* session, int type, uint8_t* state)
{
    const int result = o_inputState(session, type, state);
    static std::atomic<uint32_t> s_last{0};
    if (result >= 0 && state != nullptr && (type & 3) != 0)
    {
        const uint32_t menu = *(const uint32_t*)(state + 8) & 0x01100000;  // ovrButton_Enter (left menu button), Home
        if (s_last.exchange(menu) != menu)
            log::info("menu button %s (%08x)", menu ? "pressed" : "released", menu);
    }
    return result;
}

static FARPROC WINAPI HookGetProcAddress(HMODULE module, LPCSTR name)
{
    FARPROC real = o_getProcAddress(module, name);
    if (real == nullptr || ((ULONG_PTR)name >> 16) == 0 || strncmp(name, "ovr_", 4) != 0)
        return real;
    if (strcmp(name, "ovr_SetControllerVibration") == 0)
    {
        o_vibrate = (VibrateFn)real;
        return (FARPROC)&SetVibration;
    }
    if (strcmp(name, "ovr_SubmitControllerVibration") == 0)
    {
        o_submit = (SubmitFn)real;
        log::info("watching controller vibration");
        return (FARPROC)&SubmitVibration;
    }
    if (strcmp(name, "ovr_GetSessionStatus") == 0)
    {
        o_sessionStatus = (SessionStatusFn)real;
        return (FARPROC)&SessionStatus;
    }
    if (strcmp(name, "ovr_GetInputState") == 0)
    {
        o_inputState = (InputStateFn)real;
        return (FARPROC)&InputState;
    }
    return real;
}

static bool HookImport()
{
    const auto& dir = g_nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT];
    if (dir.VirtualAddress == 0)
        return false;
    for (auto* d = (IMAGE_IMPORT_DESCRIPTOR*)(g_exe + dir.VirtualAddress); d->Name != 0; ++d)
    {
        if (_stricmp((const char*)(g_exe + d->Name), "KERNEL32.dll") != 0 || d->OriginalFirstThunk == 0)
            continue;
        auto* names = (IMAGE_THUNK_DATA64*)(g_exe + d->OriginalFirstThunk);
        auto* iat = (IMAGE_THUNK_DATA64*)(g_exe + d->FirstThunk);
        for (; names->u1.AddressOfData != 0; ++names, ++iat)
        {
            if (IMAGE_SNAP_BY_ORDINAL64(names->u1.Ordinal))
                continue;
            if (strcmp((const char*)((IMAGE_IMPORT_BY_NAME*)(g_exe + names->u1.AddressOfData))->Name, "GetProcAddress") != 0)
                continue;
            DWORD old;
            if (!VirtualProtect(&iat->u1.Function, 8, PAGE_READWRITE, &old))
                return false;
            o_getProcAddress = (GetProcAddressFn)iat->u1.Function;
            iat->u1.Function = (ULONGLONG)&HookGetProcAddress;
            VirtualProtect(&iat->u1.Function, 8, old, &old);
            return true;
        }
    }
    return false;
}

// ------------------------------------------------------------------ start-up
static void Hook(const char* label, void* target, void* detour, void** original)
{
    if (target == nullptr)
    {
        log::error("not found in this version of the game: %s", label);
        return;
    }
    MH_STATUS s = MH_CreateHook(target, detour, original);
    if (s == MH_OK)
        s = MH_QueueEnableHook(target);
    if (s == MH_OK)
        log::info("hooked %s at +0x%x", label, Rva(target));
    else
        log::error("could not hook %s at +0x%x: %s", label, Rva(target), MH_StatusToString(s));
}

static std::wstring g_dir;  // bin\win10\LoneEcho2_bhaptics\ (with the backslash)

static DWORD WINAPI Worker(LPVOID)
{
    load_config(g_dir + L"LoneEcho2_bhaptics.ini");
    log::set_debug(g_config.debug_log);
    const bool started = haptics::start(g_dir + L"bhaptics_library.dll", g_config.app_id, g_config.api_key);
    if (!started)
        log::error("no haptics: see above. The game runs normally.");
    bool greeted = false;
    for (int n = 0;; ++n)
    {
        Sleep(10);
        effects::tick();
        if (n % 50 != 0)
            continue;
        if (started && !greeted && haptics::connected())
        {
            greeted = true;
            log::info("connected to the bHaptics Player");
            haptics::play("Heartbeat");
        }
        log::flush();
    }
}

// Runs before any of the game's code, so nothing here may load a DLL or wait for a thread.
static void Start()
{
    CreateDirectoryW(g_dir.c_str(), nullptr);
    log::open(g_dir + L"LoneEcho2_bhaptics.log");
    g_exe = (uint8_t*)GetModuleHandleW(nullptr);
    g_nt = (IMAGE_NT_HEADERS64*)(g_exe + ((IMAGE_DOS_HEADER*)g_exe)->e_lfanew);
    g_exeSize = g_nt->OptionalHeader.SizeOfImage;
    log::info("LoneEcho2_bhaptics " LE2BH_VERSION_STRING ", loneecho2.exe timestamp %08lX", g_nt->FileHeader.TimeDateStamp);
    ReadSymbols();
    if (MH_Initialize() != MH_OK)
    {
        log::error("MinHook failed to start: no haptics");
        log::flush();
        return;
    }
    uint8_t* a = CallAfterSymbol("delegate_Killed");
    if (a != CallAfterSymbol("delegate_OnReleasedByPlayer"))
        a = nullptr;  // two callers must agree
    uint8_t* b = CallAfterSymbol("event_sound_player_collision");
    Hook("event bus A", a, (void*)&le2_stub_event_a, &le2_original_event_a);
    if (b == nullptr || b != a)
        Hook("event bus B", b, (void*)&le2_stub_event_b, &le2_original_event_b);
    Hook("player kill", FindFunctionWithText("You have died from %s to the %s."), (void*)&le2_stub_kill, &le2_original_kill);
    Hook("Wwise PostEvent", (void*)GetProcAddress((HMODULE)g_exe, "?PostEvent@SoundEngine@AK@@YAKK_KKP6AXW4AkCallbackType@@PEAUAkCallbackInfo@@@ZPEAXKPEAUAkExternalSourceInfo@@K@Z"),
         (void*)&PostEvent, (void**)&o_postEvent);
    Hook("Wwise SetPosition", (void*)GetProcAddress((HMODULE)g_exe, "?SetPosition@SoundEngine@AK@@YA?AW4AKRESULT@@_KAEBVAkTransform@@@Z"),
         (void*)&SetPosition, (void**)&o_setPosition);
    Hook("Wwise SetDefaultListeners", (void*)GetProcAddress((HMODULE)g_exe, "?SetDefaultListeners@SoundEngine@AK@@YA?AW4AKRESULT@@PEB_KK@Z"),
         (void*)&SetDefaultListeners, (void**)&o_setDefaultListeners);
    const MH_STATUS s = MH_ApplyQueued();
    if (s != MH_OK)
        log::error("MinHook: %s", MH_StatusToString(s));
    if (!HookImport())
        log::error("GetProcAddress import not found: grabs and bumps play at a fixed strength");
    log::flush();
    if (HANDLE t = CreateThread(nullptr, 0, Worker, nullptr, 0, nullptr))
        CloseHandle(t);
}

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID)
{
    if (reason != DLL_PROCESS_ATTACH)
        return TRUE;
    DisableThreadLibraryCalls(module);
    ResolveRealWinmm();
    wchar_t path[MAX_PATH] = L"";
    GetModuleFileNameW(nullptr, path, MAX_PATH);
    wchar_t* file = wcsrchr(path, L'\\');
    if (file == nullptr || _wcsicmp(file + 1, L"loneecho2.exe") != 0)
        return TRUE;  // another program in this folder (the crash reporter): pass-through only
    file[1] = 0;
    g_dir = std::wstring(path) + L"LoneEcho2_bhaptics\\";
    if (wcsstr(GetCommandLineW(), L"-nomods") == nullptr)
        Start();
    return TRUE;
}
