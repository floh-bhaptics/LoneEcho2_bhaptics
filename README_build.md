# LoneEcho2_bhaptics: building and development

## Workspace events

Create these in the bHaptics portal **in lowercase**. The code uses CamelCase and lowercases before calling the SDK. The
third parameter of `registryAndInit` is always an empty string.

| Event | When | Notes |
|---|---|---|
| `heartbeat` | once, when connected to the bHaptics Player | |
| `grab_l`, `grab_r` | the hand grabs something | intensity follows the game's own controller vibration |
| `pushoff_l`, `pushoff_r` | letting go while moving yourself | |
| `thruster_l`, `thruster_r` | hand thruster on | loop without a pause, stopped at once when the thruster stops: the pattern can have any length |
| `boost`, `brake` | back boost, brake | not seen in the game yet |
| `bump` | the body hits something | design it for the **front**; rotated toward the hit (angleX, offsetY), intensity from the game |
| `bumpdown` | the same, moving mostly downwards | at the bottom of the vest, not rotated. The game doesn't report all of these, so a sudden end of a fall counts too |
| `toolselect_l`, `toolselect_r` | the button on that wrist: opens the tool wheel | with only one tool it takes the tool out directly |
| `toolequip_l/_r`, `toolunequip_l/_r` | a tool is taken out / put away | switching plays both, about 0.8 s apart |
| `scanner_l`, `scanner_r` | the scanner's trigger is held | loop |
| `magehand_l`, `magehand_r` | the mage hand's trigger is held | loop |
| `faraday_l`, `faraday_r` | the faraday projector fires | once; weaker when there is nothing to project onto |
| `cutterbeam_l/_r` | the cutter beam is on | loop, light |
| `cuttercut_l/_r` | the beam is cutting something | loop, stronger, on top of the beam |
| `cutdone_l`, `cutdone_r` | a piece is cut off | |
| `lamptrigger` | the headlamp is switched on or off | recognized by its two sounds (`on_sound`); the same event for both |
| `gunshot_l`, `gunshot_r` | the cure gun fires | only the right hand seen so far |
| `damage` | biomass touches the player | comes about every 190 ms while it lasts: keep it short (up to 200 ms) |
| `sporedamage` | spores from a burst cyst hurt the player | one hit, replaces `damage` |
| `cystburst` | a cyst bursts and pushes the player away | a blast; the direction is not known, so front or all around |
| `death` | the player dies | not seen in the game yet |

AppId / ApiKey: `src/config.h`. `[bHaptics]` in the ini overrides them.

## Building

Visual Studio with the C++ workload, open `LoneEcho2_bhaptics.sln`, build `Release|x64`. The post-build step writes
`bin\Release\LoneEcho2_bhaptics.zip` and, if `Le2GameDir` contains the game, copies the mod there.

## How it works

- `winmm.dll` next to `loneecho2.exe` is loaded before the game's code. All winmm calls go on to the real DLL (`stubs.asm`).
- `main.cpp` finds the functions to hook at start-up, without fixed addresses:
  - The game fires every named event (`delegate_*`, `event_sound_*`, ...) through two functions with the 64-bit name hash
    in rdx. They are found as the call that follows the code loading `delegate_Killed` / `event_sound_player_collision`.
  - The kill function is found by its text "You have died from %s to the %s.".
  - Wwise's `SetPosition` is exported by the exe; the sound listener is the head. So is `PostEvent`,
    for things that only make a sound (`on_sound`).
  - `ovr_*` functions are wrapped when the game asks `GetProcAddress` for them.
- `effects.cpp` decides what to play. A new effect usually is one more `case symbol("...")` in `on_event`.
- With `[General] DebugLog=1` the log lists every event with its name and every sound with its id: that is how to find
  events for new effects. Each build overwrites the ini in the game folder, so set it in `config\LoneEcho2_bhaptics.ini`.

Tested with loneecho2.exe timestamp `61789EDA` (27 October 2021).

## Credits

- [le2-mod-engine](https://github.com/kotorvr/le2-mod-engine) by kotorvr (MIT): winmm pass-through and import hook.
- [echo-symbols](https://github.com/Dualgame/echo-symbols): the name hash.
- [MinHook](https://github.com/TsudaKageyu/minhook) (BSD 2-clause).
