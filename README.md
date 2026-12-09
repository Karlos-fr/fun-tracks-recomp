# fun-tracks-recomp

A modern, cross-platform recompilation of Fun Tracks (Ignition Entertainment, 1997), built from the C code reconstructed by [fun-tracks-decomp](https://github.com/Karlos-fr/fun-tracks-decomp).

Targets: Windows, Linux, macOS, Android, Web. Renderers: the original software renderer, Direct3D (Windows), Vulkan, OpenGL ES / WebGL.

The game data is not included: you need an installation of Fun Tracks.

Roadmap: [PLAN.md](PLAN.md).

## Building

Requirements (Windows): Visual Studio 2022 (C/C++ tools and MASM), CMake 3.28 or later.

```
git clone --recurse-submodules https://github.com/Karlos-fr/fun-tracks-recomp.git
cmake --preset windows-x86
cmake --build --preset windows-x86
```

The game imported from the decomp is `build/windows-x86/Release/fun_tracks_recomp.exe`: run it from the folder of a Fun Tracks installation. On Windows 10/11, this 8-bit DirectDraw game needs the `DWM8And16BitMitigation` compatibility setting (`__COMPAT_LAYER` variable or the Compatibility tab). The original resources (icon, multiplayer dialog) are optional: see `local/settings.cmake.example`.

### Recomp settings

On first launch, `fun_tracks_recomp.ini` is created in the game data folder with the 29 settings and
their default values. Keys and values are in English (`engine=software`, `weather=rain`,
`mipmaps=yes`…), with no spaces around `=`. An existing file keeps its choices and comments; its old
keys and values are translated when read. Missing values keep their default without the existing
file being filled in. List of keys, values and old names: [docs/SETTINGS.md](docs/SETTINGS.md).

### Split-screen play

With a 3D engine, up to six players: at most two on the keyboard (its left and right halves), the
others on gamepads. MULTI PLAYER → SPLITSCREEN: each gamepad joins or leaves with Y, the left half
of the keyboard with any of its keys; then everyone picks their car at the same time, each in their
own frame. Views split and merge as the race goes: players close to each other share a view, those
who move apart get their own (from 1 to 6 views). Each player sets their device and controls
(OPTIONS → PLAYERS, Select on the "join" screen, PLAYERS line of the pause menu); whoever pauses
drives the pause menu with their device. The software engine keeps the 1997 two-player mode. Plan
and design choices: [docs/MULTIPLAYER_PLAN.md](docs/MULTIPLAYER_PLAN.md); player keys:
[docs/SETTINGS.md](docs/SETTINGS.md).

### Network play

From 2 to 6 machines (PC or Android handheld), one player per machine. MULTI PLAYER → NETWORK GAME
opens the lobby: NAME (player 1's name, shown to the others), CREATE A GAME, or join a game. Games on
the local network show up in the list by themselves; over the Internet, type the host's address (IP
or name) in ADDRESS, then JOIN THIS ADDRESS. The name and address are typed on the keyboard (the
on-screen keyboard on Android) or with the gamepad: up and down change the last letter, right adds
one, left deletes it. The rest is the 1997 game: the host picks the mode (single race, time limit or
chase), the track, and starts the race.

- **Port**: UDP 17970 for the game, 17971 for discovery on the local network (`network_port`
  setting). To play over the Internet, the host opens or forwards UDP port 17970 on their router to
  their PC; guests have nothing to open.
- **Version**: all machines must run the same recomp version; otherwise the host refuses the guest
  (OTHER VERSION).
- **Lobby messages**: GAME NOT FOUND (address, port or router), GAME STARTED OR FULL (the host has
  already started the race, or the game is full), PORT IN USE (another game is already listening on
  that port), HOST HAS LEFT. During a race, a host that disappears is noticed within a few seconds.
- **Over the Internet**: the other players' cars are smoothed on screen, and their state is sent 30
  times per second when the link is slow. Round-trip time and packet loss are shown on the game's
  page.

Plan, design choices and tests (several copies on one PC: `tools/net/net_games.py`):
[docs/NETWORK_PLAN.md](docs/NETWORK_PLAN.md); what the original did:
[docs/NETWORK_ANALYSIS.md](docs/NETWORK_ANALYSIS.md).

### Android (handheld consoles with gamepads)

Requirements: Android Studio (SDK, NDK 30 and CMake 4.1 installed through its SDK manager), Python,
and the original game icon set in `local/settings.cmake` (`FT_ICON_FILE`, see
`local/settings.cmake.example`). With Android Studio's Java (`JAVA_HOME`):

```
cd android
gradlew assembleRelease
adb install -r app/build/outputs/apk/release/app-release.apk
```

The package (64-bit ARM, Android 10 or later) does not contain the game data: copy the folder of a
Fun Tracks installation into `Android/data/com.karlos.funtracks/files/` on the device (adb or USB
cable). In the menus, gamepad buttons are turned into game keys; in a race, each gamepad drives its
player's car with that player's own controls, and the game's key page also accepts buttons
("PAD A"...). The Java part of SDL is taken from its archive at build time.

Full check before a commit: `powershell -File tools\check.ps1`.
Error detectors (AddressSanitizer, UndefinedBehaviorSanitizer) on the harness scenarios: `powershell -File tools\check_sanitizers.ps1 -GameDir <game folder>` (LLVM installed for clang-cl).
3D rendering test bench (captures compared with references, back-to-back races): `powershell -File tools\render_check.ps1 -GameDir <game folder>` (`-Update` to refresh the references, `-Stress N` for N back-to-back races).
Texture packs (TEXTURES line of the display options, 3D engine): a subfolder of `packs\` in the game data that mirrors the paths of the game files, with one image of any size, in the original's proportions, per replaced image (`CARS\Cars.tex\00.png`: page 0 of `CARS\Cars.tex`; `LEVELS\Canada\CANADA.TEX\05\0_128_64_64.png`: one texture of a page, compressed by the graphics card and kept in `.cache`; `H_pan1.pic\0_72_157_130.png`: one block of the `H_pan1.pic` sheet; `fonts\POS_H.LFT\0036.png`: one letter); `tools\dump_textures.py` and `tools\dump_interface.py` extract the original images under these names, `tools\make_pack.py` builds a pack from page images or interface elements (docs/TEXTURE_PACKS_PLAN.md). How the HD pack was made: [docs/HD_PACK_TOOLS.md](docs/HD_PACK_TOOLS.md).
Architecture of the recomp layer (the game declares, the renderer executes): [docs/RECOMP_LAYER_PLAN.md](docs/RECOMP_LAYER_PLAN.md).
Code conventions: [CONVENTIONS.md](CONVENTIONS.md).

### 3dfx version

In 3D, OPTIONS → 3DFX sets the rendering differences of the 1997 3dfx edition (`fun_3dfx.exe`), one
per line or all at once (PRESET): TFX atlas effects in true colour, redrawn track scenery, rain as
light streaks, semi-transparent shadows, dithered 16-bit colours. Analysis, comparisons with the
original and tools: [docs/3DFX_PLAN.md](docs/3DFX_PLAN.md).

Publishing an alpha release (files, CHANGELOG, README of the releases repository): [docs/RELEASE.md](docs/RELEASE.md).
