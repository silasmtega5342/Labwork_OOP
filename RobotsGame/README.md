# Robots

Turn-based console game in C++17 (OOP course, lab 3).

## Build

With make (GNU make or mingw32-make):

    make

With CMake:

    cmake -S . -B build
    cmake --build build

Without either (in a Unix-style shell such as Git Bash):

    g++ -std=c++17 -Isrc src/*.cpp src/*/*.cpp -o game

## Run

Start the game from the project root, so it finds the `config/` folder:

    ./game          (Windows: game.exe)

Files created while playing: `savegame.sav` (save slot), `info.log` and
`errors.log` (logs, or `game.log` with a single log file).

## Controls

Default keys (change them in `config/controls.cfg`):

| Key   | Command                                   |
|-------|-------------------------------------------|
| W A S D | move, move the cursor, move in menus    |
| .     | wait (end the turn)                       |
| E     | use an ability                            |
| Enter | confirm                                   |
| X     | cancel / back                             |
| P     | save the game                             |
| L     | load the game                             |
| Q     | back to the main menu                     |

## Configuration (`config/`)

| File           | Purpose                                                      |
|----------------|--------------------------------------------------------------|
| controls.cfg   | key bindings                                                 |
| levels.txt     | levels of the "fixed levels" mode                            |
| style.cfg      | symbols and colors of the map (used by `FileStyle`)          |
| logging.cfg    | which log levels are enabled (also changed in the game menu) |

If a file is missing or invalid, the game falls back to defaults and tells
the player what was wrong.

## Source layout (`src/`)

| Folder     | Contents                                                              |
|------------|-----------------------------------------------------------------------|
| app        | `Application` (the main loop) and the file paths it uses              |
| game       | `Game<LevelGenerator>`, level session, movement, enemy AI, difficulty |
| entities   | `Robot`, `Field`, `Cell`, `Factory`, `Position`                       |
| abilities  | ability interface and the four abilities, ability catalog             |
| statuses   | status interface and statuses, status catalog and registry            |
| items      | inventory, items, item registry                                      |
| levels     | `Level`, level file parser, fixed / random / endless generators       |
| input      | commands, key bindings and their file loader, input handler           |
| rendering  | `Renderer<Style>`, `StandardStyle`, `FileStyle`, theme loader         |
| saving     | game snapshot, writer, reader, validator, restorer, `SaveManager`     |
| logging    | `Logger<Output>`, single/split file outputs, log settings, event log  |

Compile-time choices are made in `src/main.cpp`:

    Application<FileStyle, SplitFileOutput> application;

* first parameter: `StandardStyle` (fixed symbols) or `FileStyle` (read from `config/style.cfg`)
* second parameter: `SingleFileOutput` (one log file) or `SplitFileOutput` (information and errors in separate files)
