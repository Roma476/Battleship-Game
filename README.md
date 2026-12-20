# Battaglia Navale

A C implementation of the classic Battleship game, playable from the terminal on Windows, Linux, and macOS. Supports matches between two human players or against a bot with a semi-intelligent shooting strategy.

> **Language note:** the game interface is currently available in Italian only. An English version is in progress.

Developed by **Friciu Robert Gabriel** as a school project, January–March 2026.

## Installation and build

First make sure you have **GCC** installed.

**From a Windows terminal:**

```bash
gcc main.c game.c board.c bot.c platform.c -o battaglia_navale.exe
.\battaglia_navale.exe
```

**From a Linux or macOS terminal:**

```bash
gcc main.c game.c board.c bot.c platform.c -o battaglia_navale
./battaglia_navale
```

**With Visual Studio Code**: install the [C/C++] extension, then run the appropriate command above in the integrated terminal.

## Game modes

**Player vs Player** — two players take turns on the same PC. A 3-second countdown runs between turns so neither player can peek at the other's board.

**Player vs Bot** — the bot places its ships randomly at the start, then fires using a two-phase strategy: it searches by shooting on a checkerboard pattern `(r+c) % 2 == 0`, and once it scores a hit it targets adjacent cells until the ship is sunk.

## Repository structure

```
├── main.c       — program entry point
├── game.c/.h    — game flow, input and win detection
├── board.c/.h   — ship placement and board rendering
├── bot.c/.h     — bot AI
├── platform.c/.h — operating-system-specific screen clearing and delays
└── game_types.h — shared game data types and constants
```

## Board legend

```
~   open water (not yet targeted)
N   your ship (visible during placement only)
X   ship hit
:   missed shot
```