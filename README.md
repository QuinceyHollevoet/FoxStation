# FOX Game Library

FOX Game Library is a desktop application for organizing a local game collection,
viewing box art and game details, and launching games with a configured emulator.
It is built with Qt 6 and C++20. SDL 3 provides game-controller input.

## Features

- Library pages for PlayStation, Xbox, Nintendo, and all games.
- Automatic game discovery based on supported file types and console folder names.
- Optional box art matched to game filenames.
- Dark and light grayscale themes.
- Per-console emulator selection and game launching.
- Steam-inspired game profile dialogs.
- DualSense controller navigation for the library, game-action popup, and dialogs.
- Separate updater and uninstaller applications.

The navigation icons are regular SVG files in `assets/app`. CMake copies them
beside the main executable under `assets/app` for build and install output.

## Requirements

- Qt 6 with the Qt Widgets, Concurrent, SVG, and Network components.
- A C++20 compiler, CMake 3.16 or newer, and Ninja for the command-line
  example below.
- An internet connection for the first CMake configure; CMake downloads the
  pinned SDL 3 source archive automatically.

On Windows, use a Qt kit and compiler that match. For example, the Qt 6 MinGW
64-bit kit should be built with its matching MinGW toolchain. Visual Studio
Code users can install the CMake Tools and C/C++ extensions and select the Qt
MinGW kit from **CMake: Select a Kit**.

## Build

Open the project folder in Qt Creator and select a Qt 6 kit, or add the
matching Qt MinGW compiler and Ninja to `PATH` and configure from a terminal:

```powershell
cmake -S . -B build -G Ninja -DCMAKE_PREFIX_PATH="C:\Qt\6.12.1\mingw_64"
cmake --build build
```

Change the Qt path to match your installation. The build produces the main
application, updater, and uninstaller. In VS Code, CMake Tools can select the
kit and configure/build without manually setting these paths.

## Set up your library

1. Start FOX Game Library.
2. Select **System → Game Directory** and choose the folder containing your
   collection.
3. Organize games under console-named folders, such as `NES`, `SNES`, `PS2`,
   `PlayStation 3`, `Nintendo 64`, or `Xbox 360`. The scanner uses folder names,
   file extensions, and minimum file sizes to identify games.
4. Optionally select **System → Box Art** and choose a folder of `.png`,
   `.jpg`, or `.jpeg` images. Name each image to match the game file's base
   filename (for example, `Example Game.png` for `Example Game.iso`).
5. Select **System → Set Emulator → [console]** and choose that console's
   emulator executable (`.exe` on Windows).

Settings are saved in the application's Qt `AppDataLocation`. Click a game to
open its action menu, then choose **Launch Game** or **Game Profile**. **Launch
Game** starts the configured emulator executable and passes the game's file
path as its first command-line argument;
emulator-specific command-line options are not configurable in the application
yet. The library minimizes after a successful launch so the emulator can take
focus and receive controller input; use Alt+Tab to return.

## Controller

Connect a DualSense controller by USB or Bluetooth. SDL 3 detects controllers
when the application starts and while it is running.

| Input | Action |
| --- | --- |
| D-pad or left stick | Move focus through buttons and the game-action popup |
| Cross | Activate the focused button or game action |
| Circle | Go back or cancel the current dialog/game-action popup |
| L1 / R1 | Switch library pages |

Controller navigation is also available in the updater and uninstaller
dialogs. The menu bar is controlled with a mouse or keyboard. Keyboard and
mouse input remain available throughout the application.

## Notes

- Game discovery depends on the folder names and file formats recognized by
  the scanner. Unsupported files or files below a console's minimum size may
  not appear.
- FOX Game Library does not include games or emulators. You must provide your
  own legally obtained game files and emulator installations.

## Legal notices and Qt LGPL compliance

FOX Game Library dynamically links Qt 6 shared libraries on supported platforms.
The Qt libraries are not compiled into the application executables, allowing Qt
to be replaced with a compatible LGPL-licensed Qt build.

Third-party license texts and source availability information are in
[THIRD_PARTY_NOTICES.txt](THIRD_PARTY_NOTICES.txt) and [LICENSES/](LICENSES/).
Installed distributions place these files in
`share/licenses/FoxGameLibrary`.

To rebuild and relink FOX Game Library against Qt:

```powershell
cmake -S . -B build -G Ninja -DCMAKE_PREFIX_PATH="C:\Qt\6.12.1\mingw_64"
cmake --build build
cmake --install build --prefix "C:\FOX Game Library"
```
