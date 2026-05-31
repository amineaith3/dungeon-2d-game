# Dungeon Game Engine

A text-based 2D Dungeon Game Engine built entirely in C from scratch.

## Features
- **Map Exploration**: Navigate a 3-floor grid system (0 to 2). You are `@`, walls are `#`, floors are `.`.
- **Entities**: Encounter Enemies (`E`) and Dragons (`%`).
- **Combat Mechanics**:
  - **Enemies (`E`)**: Simple turn-based combat. You and the enemy take turns attacking until one dies. Critical hits (x2 damage) occur on high dice rolls!
  - **Dragons (`%`)**: When you get adjacent to a Dragon, you must roll a D20. If your roll + your Power > Dragon's Power, you slay it and earn 5 coins. If you fail, you take 2 damage points to HP and lose 2 Power (`[power-2]`).
- **Inventory & Progression**: Check your stats and coins using the Inventory (`I`). You can exchange 10 coins for 3 power points.
- **Winning the Game**: Traverse down to Floor 2 using stairs (`>`), retrieve the Key (`K`), and make your way back up (`<`) to your original starting position on Floor 0.

## Architecture
The code is modular and separated into logical components:
- `include/engine.h`: Core structs and definitions.
- `src/main.c`: Game initialization and entry point.
- `src/engine.c`: Main game loop and input processing.
- `src/map.c`: Map generation, tile states, and rendering.
- `src/player.c`: Player movement, boundary checks, and inventory.
- `src/combat.c`: Combat resolution and entity interactions.

## How to Build and Run
**Prerequisites**: GCC (MinGW on Windows) and Make.

1. Open your terminal in the project directory.
2. Compile the project using:
   ```bash
   make
   ```
3. Run the executable:
   ```bash
   ./dungeon_engine
   ```

## Controls
- `W` : Move Up
- `S` : Move Down
- `A` : Move Left
- `D` : Move Right
- `I` : Open Inventory
- `Q` : Quit Game
