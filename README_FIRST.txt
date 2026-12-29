CODE CRASH - GODOT 4.5 + C++ GDExtension
========================================

IMPORTANT:
This is a starter game project. The C++ source and Godot project files are included.
The compiled Windows DLL is NOT included; you must build it on your computer.

CONTROLS
--------
A / LEFT ARROW  = move left
D / RIGHT ARROW = move right
R               = restart after Game Over

GAME MECHANICS
--------------
- Auto-bouncing player
- Normal and moving platforms
- Fragile platforms: low impact cracks/reduces bounce; high impact breaks
- Red and spiky platforms are dangerous
- Three lives
- Height-based score
- Game Over and restart

REQUIREMENTS
------------
1. Godot Engine 4.5 (standard Windows x86_64 build).
2. Visual Studio 2026 with Desktop development with C++ installed.
3. CMake installed and available in PATH.
4. Git installed and available in PATH.

BUILD WITH VISUAL STUDIO
------------------------
Open "Developer PowerShell for VS 2026" from the Windows Start menu.

Change directory to this project folder. Example:
    cd "$HOME\Downloads\CodeCrash_Godot45_CPP"

Configure:
    cmake -S . -B build -G "Visual Studio 18 2026" -A x64

Build Debug:
    cmake --build build --config Debug

Build Release:
    cmake --build build --config Release

If CMake says it does not know the generator "Visual Studio 18 2026":
    1. Run: cmake --help
    2. Find the exact Visual Studio generator listed.
    3. Replace the generator name in the configure command with that exact name.
Do not guess a generator version.

The first CMake configure downloads godot-cpp from its official GitHub repository.
This requires an internet connection.

OPEN IN GODOT
-------------
1. Open Godot 4.5.
2. Choose Import.
3. Select this folder's project.godot.
4. Wait for the project to import.
5. Build the C++ extension first (instructions above).
6. Press F6 or F5 to run.

EXPECTED DLL LOCATIONS
---------------------
Debug:
    bin/windows/debug/code_crash.dll

Release:
    bin/windows/release/code_crash.dll

TROUBLESHOOTING
---------------
- "cmake is not recognized": install CMake and reopen Developer PowerShell.
- "git is not recognized": install Git and reopen Developer PowerShell.
- "No C++ compiler found": modify Visual Studio installation and add Desktop development with C++.
- "Cannot find path": first run `dir`, then use `cd` with the actual extracted folder path.
- "Cannot load GDExtension": confirm the DLL exists in the matching Debug/Release folder and that Godot is 4.5 x86_64.
- If the generator name is rejected, use the exact name printed by `cmake --help`.

NOTE
----
This version uses simple shapes drawn in C++ so it does not require downloaded character art.
The project can be expanded later with custom sprites, sound effects, menus, and animations.
