# RAGE9 Achievement Notifier

**Languages:** **English** · [Português (BR)](docs/readme/README.pt-BR.md) · [Español](docs/readme/README.es.md)

Standalone C++17 mod (zero external dependencies) that intercepts real-time achievement events in **RAGE9** runners/ports, renders **2026-style** notifications for **Vice Neon**, **Xbox Series**, **PlayStation 5**, or **Steam**, includes a rebindable in-game **`F7`** overlay with the full list of 55 achievements, and exports `rage9-achievements-events.json` (optionally compatible with Playnite's **Local Achievements** plugin).

---

## Previews

![Overlay Animations Preview](docs/previews/preview-animations.gif)

| `F7` Overlay — Settings | `F7` Overlay — Achievements (`X / 55`) |
| :---: | :---: |
| ![Overlay Settings](docs/previews/overlay-config.png) | ![Overlay Achievements](docs/previews/overlay-lista.png) |

---

## Features

- **Zero dependencies**: a single `rage9_ach_notifier.dll` file inside the runner's `mods\` folder (does not require `bbc_mods`, `VISE`, or Playnite running).
- **4 customizable 2026 styles (`F7` / custom hotkey)**:
  - **Vice Neon (2026)**: deep plum-obsidian glass card dropping in at top-center with hot-pink-to-purple neon top bar, animated light sweep, cyan/gold rare highlights, and synthwave chime.
  - **Xbox Series (2026 Visual Refresh)**: expanding bottom-center pill with laurel wreaths, stylized icon (Standard Trophy / Rare Diamond / Mythic Star at 100%), `G` badge, achievement artwork, and animated pulse ring.
  - **PlayStation 5 (2026)**: compact dark card sliding in at the top-right corner with `52x52` artwork, colored mini trophy (**Bronze / Silver / Gold / Platinum**), and `X / 55` counter.
  - **Steam (2026)**: bottom-right slide-up card with `56x56` artwork, **radiant golden glow** on rare/mythic achievements, and partial progress bar.
- **Native audio per platform & rarity**: built-in 44.1 kHz PCM synthesis for standard, rare/gold, platinum/mythic, and progress events — plus optional `.wav` overrides in `mods\sounds\` (`vice.wav`, `vice_rare.wav`, `vice_mythic.wav`, `xbox.wav`, `xbox_rare.wav`, `ps5.wav`, `ps5_gold.wav`, `ps5_platinum.wav`, `steam.wav`, `steam_rare.wav`, `progress.wav`).
- **Real-time progress (`1%..99%`) without false positives**: notifies only when percentage strictly advances (`percent > previous`), stores progress separately from unlocks (`100%`), and silently suppresses the initial burst when loading a save (toggleable via **Notify on save load** in `F7`).
- **Full 3-language support**: **Auto** (detects Windows locale), **Português (BR)**, **English**, and **Español** — translates the entire `F7` UI, notifications, and all **55 achievements** (titles and descriptions).
- **Smart modal `F7` panel**:
  - Blocks game clicks, camera, and input while open (`ESC`, `F7`, or clicking outside restores control).
  - Never overlaps other applications outside the game (anchored to the runner window; hides automatically on Alt+Tab).
  - **ACHIEVEMENTS (`X/55`)** tab with filters (**All / Unlocked / Progress / Locked**), Gamerscore/Tier summary, overall bar, timestamps, and mouse/keyboard scrolling.
- **Conflict-free overlay (Win32 Layered + GDI+)**: does not hook `IDXGISwapChain::Present`, avoiding crashes with **DLSS Frame Generation**, **XeSS FG**, **OptiScaler**, and **MFG Unlocker**.

---

## Installation on Runners & Ports

Copy `dist\mods\rage9_ach_notifier.dll` into the appropriate `mods\` folder for your runner/port layout:

| Runner / Port | Where to place the DLL | Where to place optional icons (`1.png..55.png`) |
| :--- | :--- | :--- |
| **Vodka** | `Vodka\mods\rage9_ach_notifier.dll` | `Vodka\mods\icons\` |
| **Clancy** | `Clancy\bin\mods\rage9_ach_notifier.dll` | `Clancy\bin\mods\icons\` |
| **LarpNeo** | `LarpNeo\bin\mods\rage9_ach_notifier.dll` | `LarpNeo\bin\mods\icons\` |
| **LarpCity** | `LarpCity\bin\mods\rage9_ach_notifier.dll` | `LarpCity\bin\mods\icons\` |
| **Doomsday / Others** | `<ExecutableFolder>\mods\rage9_ach_notifier.dll` | `<ExecutableFolder>\mods\icons\` |

> **General rule:** if the port's main executable is inside a `bin\` subfolder, use `bin\mods\`. If the executable is at the runner root, use `mods\`.

### Usage
1. With the game closed, copy `rage9_ach_notifier.dll` to the runner's `mods\` folder.
2. *(Optional)* To display custom artwork in notifications and the list, place square `1.png` through `55.png` images in `mods\icons\` (not included in this repository).
3. Launch the game normally and press **`F7`** (rebindable in Settings) in gameplay to:
   - Choose **Vice Neon**, **Xbox Series**, **PS5**, or **Steam**;
   - Rebind the **Overlay Hotkey**, switch language (**Auto / PT-BR / EN / ES**), audio, real-time progress, and notify on save load;
   - Use **TEST NOTIFICATION** (cycles Standard → Progress → Rare → Mythic/Platinum);
   - Track all 55 achievements under **ACHIEVEMENTS**.

---

## Runtime-Generated Files
- `rage9_ach_notifier.ini` — preferences saved automatically when changed in `F7`.
- `rage9-achievements-events.json` — `unlocked` and `progress` store used by the overlay and 100% compatible with Playnite's **[Local Achievements](https://github.com/uWaazy/Local-Achievements/)** plugin.
- `logs\rage9-ach-notifier.log` — startup, hook, and captured event log.

---

## Companion Projects (Playnite)
- **[Local Achievements](https://github.com/uWaazy/Local-Achievements/)** — 100% compatible Playnite plugin that reads `rage9-achievements-events.json` to track unlocks and progress in your library.
- **[Dune Crimson](https://github.com/uWaazy/dune-crimson)** — companion Playnite theme designed to pair with this setup.

---

## Building (MSVC x64)
Requires Visual Studio 2022 / C++ Build Tools (`vcvars64.bat`):
```bat
build.bat
```
Output binary: `dist\mods\rage9_ach_notifier.dll`.
