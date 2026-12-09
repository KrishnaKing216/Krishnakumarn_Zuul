# Amazing Escape Island (C++)

A text-based island survival adventure game written in C++ where players explore interconnected locations, collect and use items, solve puzzles, and try to escape the island.

## Features

* **Interconnected Island Map**: Explore 15 locations—including the beach, sand castle, jungle areas, waterfall, cliff, cannon room, gem slots, and a hut—with directional exits.
* **Item & Puzzle Progression**: Collect items (`shovel`, `goldKey`, `pickaxe`, `coconut`, `dryWood`, `straw`, `torch`, and `greenGem` / `blueGem` / `purpleGem`), use them in specific rooms, and unlock rewards such as a torch and rescue ending.
* **Command Parser & Inventory**: Parse two-word player commands (`go`, `get`, `use`, `drop`, `backpack`, `roomInfo`, `help`, `quit`) and track carried items in a backpack.

## Project Structure

* `main.cpp` — Entry point / parser test harness.
* `Game.h` / `Game.cpp` — Core game loop, room and item initialization, command handling, and puzzle/escape logic.
* `Command.h` / `Command.cpp` — Represents parsed command words and optional second-word arguments.
* `Command_Words.h` / `Command_Words.cpp` — Stores and validates recognized command words.
* `Parser.h` / `Parser.cpp` — Reads and tokenizes user input lines into `Command` objects.
* `Item.h` / `Item.cpp` — Models game items, descriptions, target use rooms, actions, and reaction items.
* `Room.h` / `Room.cpp` — Models rooms, exits, descriptions, and room items (referenced by `Game` and `Item`).

## How to Build & Run

Ensure `Room.h`, `Room.cpp`, and `Parser.h` are in the same directory alongside the files above, then compile with `g++`:

```bash
g++ -std=c++17 main.cpp Game.cpp Command.cpp Command_Words.cpp Parser.cpp Item.cpp Room.cpp -o escape_island
./escape_island
```

*(Note: `main.cpp` currently exercises `Parser` directly; hook up `Game` in `main.cpp` if you want to launch the full game loop from `main.cpp`.)*

## Commands

* `go <direction>` — Move between connected rooms (e.g., `north`, `south`, `east`, `west`, `inHut`, `out`).
* `get <item>` — Pick up an item in the current room and add it to your backpack.
* `use <item>` — Use an item from your backpack in the current room.
* `drop <item>` — Drop an item from your backpack.
* `backpack` — View items currently in your backpack.
* `roomInfo` — Reprint the current room's description and items.
* `help` — Display available commands.
* `quit` — Exit the game.

## Author

Nandan Krishnakumar[cite: 10, 11, 12, 13, 14, 15, 16, 17, 18, 19]
