# GTAVI Achievement Notifier · 1.4.1

**Languages:** **English** · [Português (BR)](docs/readme/README.pt-BR.md) · [Español](docs/readme/README.es.md)

Standalone C++17 mod (zero external dependencies) that intercepts real-time achievement events in **GTA 6** runners/ports, renders custom notifications for **GTAVI · Maré** (default), **Mirage**, **Radio 99**, **Xbox Series**, **PlayStation 5**, or **Steam**, includes a rebindable in-game **`F2`** overlay with the full list of 55 achievements, and exports `rage9-achievements-events.json` (optionally compatible with Playnite's **Local Achievements** plugin).

---

## Previews

<p align="center">
  <img src="docs/previews/preview-animations.gif" alt="Overlay Animations Preview" />
</p>

| `F2` Overlay — Settings | `F2` Overlay — Achievements (`X / 55`) |
| :---: | :---: |
| ![Overlay Settings](docs/previews/f2-settings.png) | ![Overlay Achievements](docs/previews/f2-achievements.png) |

---

## Features

- **Zero dependencies**: a single `rage9_ach_notifier.dll` file inside the runner's `mods\` folder (works standalone without `VISE` or Playnite running).
- **6 customizable styles (`F2` / custom hotkey)**:
  - **GTAVI · Maré (Default)**: top-center card with tilted polaroid artwork, Georgia italic title, sunset disc with palm silhouette, and animated bottom tide bar.
  - **GTAVI · Mirage**: art-deco stepped frame with golden sunburst rays, centered double-bordered portrait, and rare/mythic colorways.
  - **GTAVI · Radio 99**: bottom-left chamfered card with `VI` gradient signal block, animated equalizer bars, and tuning frequency dial.
  - **Xbox Series (Visual Refresh)**: expanding bottom-center pill with laurel wreaths, stylized icon (Standard Trophy / Rare Diamond / Mythic Star at 100%), `G` badge, achievement artwork, and animated pulse ring.
  - **PlayStation 5**: compact dark card sliding in at the top-right corner with `52x52` artwork, colored mini trophy (**Bronze / Silver / Gold / Platinum**), and `X / 55` counter.
  - **Steam**: bottom-right slide-up card with `56x56` artwork, **radiant golden glow** on rare/mythic achievements, and partial progress bar.
- **Original audio per platform & rarity**: built-in 44.1 kHz PCM synthesis for standard, rare/gold, platinum/mythic, and progress events — plus optional `.wav` overrides in `mods\sounds\` (`mare.wav`, `mirage.wav`, `radio.wav`, `xbox.wav`, `ps5.wav`, `steam.wav`, plus `_rare`/`_mythic`/`_gold`/`_platinum` and `progress.wav`).
- **Real-time progress (`1%..99%`) without false positives**: notifies only when percentage strictly advances (`percent > previous`), stores progress separately from unlocks (`100%`), and silently suppresses the initial burst when loading a save (toggleable via **Notify on save load** in `F2`).
- **Full 3-language support**: **Auto** (detects Windows locale), **Português (BR)**, **English**, and **Español** — translates the entire `F2` UI, notifications, and all **55 achievements** (titles and descriptions).
- **Smart modal `F2` panel**:
  - Blocks game clicks, camera, and input while open (`ESC`, `F2`, or clicking outside restores control).
  - Never overlaps other applications outside the game (anchored to the runner window; hides automatically on Alt+Tab).
  - **ACHIEVEMENTS (`X/55`)** tab with filters (**All / Unlocked / Progress / Locked**), Gamerscore/Tier summary, overall bar, timestamps, and mouse/keyboard scrolling.
- **Conflict-free overlay (Win32 Layered + GDI+)**: does not hook `IDXGISwapChain::Present`, avoiding crashes with **DLSS Frame Generation**, **XeSS FG**, **OptiScaler**, and **MFG Unlocker**.

---

## Installation and updates

Close the game before installing or updating. Keep your existing `rage9_ach_notifier.ini`, `rage9-achievements-events.json`, `mods\icons\`, and `mods\sounds\`. When building locally, use `dist\` instead of the ZIP.

### 1. Standalone (`F2` overlay + notifications + JSON, no VISE required)
1. Copy `mods\rage9_ach_notifier.dll` into the active mod loader's `mods\` folder for your runner (e.g., `<runner>\mods\`).
2. Launch the game and press **`F2`** (rebindable in Settings) to configure styles, language, audio, and track all 55 achievements.

### 2. Native pause menu (**Start → Achievements**, requires [VISE 1.2.0+](https://github.com/letilav0/VISE/tree/v1.2.0))
1. Install the matching `mods\rage9_ach_notifier.dll` into the runner's `mods\` folder.
2. Locate the **active VISE root folder** — the folder containing `vise_core.dll` (you can confirm it by checking `root=...` on the first line of the active `vise.log`).
3. Copy `plugins\gtavi_achievements.asi` into `<VISE_root>\plugins\` and `scripts\gtavi_notifier.luau` into `<VISE_root>\scripts\` (next to `lib\`, keeping the exact filename).
4. Restart the game.

> **Important (Tequila Native & launchers such as ViceLauncher):** If VISE is installed inside the runner's `native\` subfolder (`native\vise_core.dll` / `native\vise.log` showing `root=<runner>\native`), extracting the ZIP only to the runner root will load `mods\rage9_ach_notifier.dll` (`F2` works), **but will NOT load the pause menu plugin or script**. In that layout, copy `gtavi_achievements.asi` to `<runner>\native\plugins\` and `gtavi_notifier.luau` to `<runner>\native\scripts\`.

> **Suspect Native & vodka-continued Native:** `gtavi_achievements.asi` only works if VISE (`vise_core.dll`) is actively loaded in Native mode (with a free top-level pause slot). Without VISE, the mod works normally via **`F2`**.

The native **Start → Achievements** page groups all 55 achievements by unlock status; focusing an entry shows its description, progress, and Gamerscore. If the native page API is unavailable, the button opens the `F2` list. Adding `scripts\gtavi_notifier.luau` also enables automatic game language detection (when `F2` is set to **Auto**, otherwise Windows language is used) and adds Settings shortcuts.

### Quick log verification
- `logs\rage9-ach-notifier.log` → `Hooked rlAchievementWriteTask::Start`
- `vise.log` (inside the active VISE folder) → `loaded plugin 'gtavi_achievements.asi'` and `[GTAVI] Achievements (ok)` *(if the DLL is missing or outdated, it logs `Waiting for matching notifier DLL`)*.

### How to use
1. *(Optional)* To display custom artwork in notifications and the list, place square `1.png` through `55.png` images in `mods\icons\` (not included in this repository).
2. Launch the game normally and press **`F2`** (rebindable in Settings) in gameplay to:
   - Choose **Maré**, **Mirage**, **Radio 99**, **Xbox Series**, **PS5**, or **Steam**;
   - Rebind the **Overlay Hotkey**, switch language (**Auto / PT-BR / EN / ES**), audio, real-time progress, and notify on save load;
   - Use **TEST NOTIFICATION** (cycles Standard → Progress → Rare → Mythic/Platinum);
   - Track all 55 achievements under **ACHIEVEMENTS**.

---

## Runtime-Generated Files
- `rage9_ach_notifier.ini` — preferences saved automatically when changed in `F2`.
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

Build outputs

- `dist\mods\rage9_ach_notifier.dll`
- `dist\plugins\gtavi_achievements.asi`
