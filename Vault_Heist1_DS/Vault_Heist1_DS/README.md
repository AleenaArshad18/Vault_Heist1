# Vault Heist: The Living Vault

C++20 and SFML 3 educational game demonstrating Binary Trees, Binary Search Trees, AVL Trees, Max Heaps and Heap Sort.

## Build in Visual Studio 2022

1. Open `Vault_Heist1_DS.slnx`.
2. Select x64 and Debug or Release.
3. Ensure SFML 3 is installed and configure include/library directories for your computer.
4. Run with the project directory as the working directory so relative assets and `levels/` data files resolve.

The project file may contain machine-specific SFML paths. Update those for the machine performing the build.

## Runtime data

- `levels/actN_levelM.json`: 20 campaign level definitions. Their seed, title, description and supported starting arrays are loaded by `LevelRepository`.
- `game_settings.dat`: settings that persist between launches.
- `leaderboard.txt`: leaderboard records.
- `endless_scores.txt`: Endless Mode run records.

**Campaign progression is session-only.** Completed levels, stars, campaign score and unlocked Acts/levels reset when the application is closed. Only settings and the separate leaderboard/Endless records persist.

## Tests and benchmarks

See `tests/README.md` and `benchmarks/README.md`. These are standalone console programs and do not require an SFML window. Run them from the project directory so relative JSON paths resolve.

## Level authoring

See [LEVEL_CREATION_GUIDE.md](LEVEL_CREATION_GUIDE.md). JSON configures existing campaign slots; adding a new slot beyond the current 20 also requires updating the fixed C++ progression and gameplay logic.
