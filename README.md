# LittleWorld 1.0.0

An offline interactive world for young children. Press keys to create animated
objects and explore landscapes, seasons, weather and times of day. No menus,
accounts, advertising or network connection are required for play.

90 object types, 13 landscapes, procedural artwork, music and sound effects.

## Run (Windows x64)

Extract the release archive and launch `LittleWorld.exe`. No installation or
Visual C++ Redistributable is required. Windows 10/11 and a working graphics
and audio driver are recommended. Some system keyboard shortcuts are suppressed
while the game is focused; Ctrl+Alt+Del remains available.

## Controls

| Key | Action |
| --- | --- |
| Space | New landscape |
| Enter | Time of day |
| Shift | Season |
| Tab | Weather |
| Alt | Clear weather |
| Ctrl | Clear landscape |
| Backspace | Clear objects |
| Delete | Clear all |
| Other ordinary keys | Spawn objects |
| F1 (Windows), Fn + F1 (macOS) | Help |
| F2 (hold 5 seconds) | Toggle diagnostics |
| F3 (diagnostics enabled) | Toggle frame-rate limit |
| Escape (hold 3 seconds) | Exit, followed by credits |

On macOS, F1 alone also works if standard function keys are enabled.
H is an ordinary object-spawning key in macOS 1.0.1 and later.

## Build from source

C++17, CMake 3.20 or newer, Visual Studio 2022 with Desktop development with C++.
The first build downloads raylib 5.5. Run from the project directory:

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release --parallel
.\build\Release\LittleWorld.exe
```

A native macOS build script (`bash build-macos.sh`) is also provided; the
Windows x64 build is the target of this release.

## Credits and license

Creator & Project Director: AnkiKur (concept, game design, testing).
AI Development Assistant: ChatGPT (architecture, programming, algorithms).

Required Notice: Copyright (C) 2026 AnkiKur

LittleWorld is licensed under the [PolyForm Noncommercial License 1.0.0](https://polyformproject.org/licenses/noncommercial/1.0.0).
See `LICENSE` for the license reference and `THIRD_PARTY_NOTICES.txt` for
upstream licensing information. Commercial licensing requires separate
permission from the copyright holder.

