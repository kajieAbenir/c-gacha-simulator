# C Gacha Simulator 2026

A lightweight, terminal-based gacha simulation engine written in C. This project allows users to simulate pull mechanics from various popular games, track their luck, and manage pull history across different banners.

## Features

- **Multi-Game Support**: Select from a variety of simulated gacha games, each with its own specific rates and pools.
- **Pull Mechanics**: Perform single pulls (1x) or multi-pulls (10x) with guaranteed rarity logic where applicable.
- **Modular Architecture**:
    - **Result Generator**: A dedicated engine to handle probability calculations and RNG.
    - **History Tracker**: A global system to check pull history and statistics across all simulated games.
- **Pity System**: (Planned) Implementation of soft and hard pity mechanics unique to each game.

## Project Structure

- `main.c`: The entry point and user interface menu.
- `generator.c`: Logic for generating pull results based on probability tables.
- `history.c`: Functions for logging and retrieving pull data.
- `games/`: Configuration files or headers defining specific game rates (e.g., Genshin, HSR, Nikke).

## Getting Started

### Prerequisites
- A C compiler (GCC, Clang, or MSVC)
- Make (optional)

### Compilation
```bash
gcc main.c generator.c history.c -o gacha_sim
```

### Usage
1. Run the executable: `./gacha_sim`
2. Select your desired game from the menu.
3. Choose to perform a 1-pull or a 10-pull.
4. View your results and check the global history to see your total "investment."

## Roadmap
- [ ] Add pity counter persistence.
- [ ] Implement "Warp/Wish" animations in ASCII art.
- [ ] Export history to CSV.