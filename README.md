# Battaglia Navale

A C implementation of the classic Battleship game, playable from the Windows terminal. Supports matches between two human players or against a bot with a semi-intelligent shooting strategy.

> **Language note:** the game interface is currently available in Italian only. An English version is in progress.

Developed by **Friciu Robert Gabriel** as a school project, January–March 2026.

## Installation and build

First make sure you have **GCC** installed. On Windows the easiest way is to install [MinGW-w64](https://www.mingw-w64.org/) and add its `bin` folder to your system PATH.

**From the terminal** (cmd, PowerShell or the VS Code integrated terminal):

```bash
gcc main.c bot.c -o battaglia_navale.exe
./battaglia_navale.exe
```

**With Visual Studio Code**: install the [C/C++](https://marketplace.visualstudio.com/items?itemName=ms-vscode.cpptools) extension by Microsoft, then use `Tasks: Run Build Task` (`Ctrl+Shift+B`) or just run the command above in the integrated terminal.

**With Dev-C++**: open the `.dev` project file and press `F11`.

> The project depends on `<windows.h>` and `Sleep()`, so it requires a Windows environment.

## Game modes

**Player vs Player** — two players take turns on the same PC. A 3-second countdown runs between turns so neither player can peek at the other's board.

**Player vs Bot** — the bot places its ships randomly at the start, then fires using a two-phase strategy: it searches by shooting on a checkerboard pattern `(r+c) % 2 == 0`, and once it scores a hit it targets adjacent cells until the ship is sunk.

## Repository structure

```
├── main.c    — game logic, board rendering, turn management
├── bot.c     — bot AI
└── bot.h     — shared header: Bot struct, constants, prototypes
```

## Board legend

```
~   open water (not yet targeted)
N   your ship (visible during placement only)
X   ship hit
:   missed shot
```