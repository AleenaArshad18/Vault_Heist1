# Vault Heist: The Living Vault

C++20 and SFML 3 educational game demonstrating Binary Trees, Binary Search Trees, AVL Trees, Max Heaps and Heap Sort.

## Build in Visual Studio 2022

1. Open Vault_Heist1_DS.slnx.
2. Select x64 and Debug or Release.
3. Ensure SFML 3 is installed and update the include and library directories in the project properties for your computer.
4. Run with the project directory as the working directory so relative assets and data files resolve.

The current project file contains machine-specific SFML paths. Replace those with your own SFML 3 installation.

## Runtime data

- levels/actN_levelM.json: campaign level definitions.
- campaign_progress.dat: saved campaign progress.
- game_settings.dat: saved settings.
- leaderboard.txt: local leaderboard.

## Tests and benchmarks

See tests/README.md and benchmarks/README.md. These are standalone console applications and do not require an SFML window.

Keep shared assets under assets/images and assets/fonts. Use relative paths, never a developer-specific absolute path.