# Battaglia Navale

A C implementation of the classic Battleship game, playable from the Windows terminal. Supports matches between two human players or against a bot with a semi-intelligent shooting strategy.

> **Language note:** the game interface is currently available in Italian only. An English version is in progress.

Developed by **Friciu Robert Gabriel** as a school project, January–March 2026.

## Installation and build

First make sure you have **GCC** installed. On Windows the easiest way is to install [MinGW-w64](https://www.mingw-w64.org/) and add its `bin` folder to your system PATH.

**From the terminal** (cmd, PowerShell or the VS Code integrated terminal):

```bash
gcc main.c game.c board.c bot.c -o battaglia_navale.exe
./battaglia_navale.exe
```

**With Visual Studio Code**: install the [C/C++] extension, then run the command above in the integrated terminal.

> The project still depends on `<windows.h>` and `Sleep()`, so it requires a Windows environment.

## Game modes

**Player vs Player** — two players take turns on the same PC. A 3-second countdown runs between turns so neither player can peek at the other's board.

**Player vs Bot** — the bot places its ships randomly at the start, then fires using a two-phase strategy: it searches by shooting on a checkerboard pattern `(r+c) % 2 == 0`, and once it scores a hit it targets adjacent cells until the ship is sunk.

## Repository structure

```
├── main.c       — program entry point
├── game.c/.h    — game flow, input and win detection
├── board.c/.h   — ship placement and board rendering
├── bot.c/.h     — bot AI
└── game_types.h — shared game data types and constants
```

## Board legend

```
~   open water (not yet targeted)
N   your ship (visible during placement only)
X   ship hit
:   missed shot
```