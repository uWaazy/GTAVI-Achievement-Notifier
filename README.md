# GTAVI Achievement Notifier · 1.3.0

**Languages:** **English** · [Português (BR)](docs/readme/README.pt-BR.md) · [Español](docs/readme/README.es.md)

Standalone C++17 mod (zero external dependencies) that intercepts real-time achievement events in **GTA 6** runners/ports, renders custom notifications for **GTAVI · Maré** (default), **Mirage**, **Radio 99**, **Xbox Series**, **PlayStation 5**, or **Steam**, includes a rebindable in-game **`F7`** overlay with the full list of 55 achievements, and exports `rage9-achievements-events.json` (optionally compatible with Playnite's **Local Achievements** plugin).

---

## Previews

![Overlay Animations Preview](docs/previews/preview-animations.gif)

| `F7` Overlay — Settings | `F7` Overlay — Achievements (`X / 55`) |
| :---: | :---: |
| ![Overlay Settings](docs/previews/f7-settings.png) | ![Overlay Achievements](docs/previews/f7-achievements.png) |

---

## Features

- **Zero dependencies**: a single `rage9_ach_notifier.dll` file inside the runner's `mods\` folder (does not require `bbc_mods`, `VISE`, or Playnite running).
- **6 customizable styles (`F7` / custom hotkey)**:
  - **GTAVI · Maré (Default)**: top-center card with tilted polaroid artwork, Georgia italic title, sunset disc with palm silhouette, and animated bottom tide bar.
  - **GTAVI · Mirage**: art-deco stepped frame with golden sunburst rays, centered double-bordered portrait, and rare/mythic colorways.
  - **GTAVI · Radio 99**: bottom-left chamfered card with `VI` gradient signal block, animated equalizer bars, and tuning frequency dial.
  - **Xbox Series (Visual Refresh)**: expanding bottom-center pill with laurel wreaths, stylized icon (Standard Trophy / Rare Diamond / Mythic Star at 100%), `G` badge, achievement artwork, and animated pulse ring.
  - **PlayStation 5**: compact dark card sliding in at the top-right corner with `52x52` artwork, colored mini trophy (**Bronze / Silver / Gold / Platinum**), and `X / 55` counter.
  - **Steam**: bottom-right slide-up card with `56x56` artwork, **radiant golden glow** on rare/mythic achievements, and partial progress bar.
- **Original audio per platform & rarity**: built-in 44.1 kHz PCM synthesis for standard, rare/gold, platinum/mythic, and progress events — plus optional `.wav` overrides in `mods\sounds\` (`mare.wav`, `mirage.wav`, `radio.wav`, `xbox.wav`, `ps5.wav`, `steam.wav`, plus `_rare`/`_mythic`/`_gold`/`_platinum` and `progress.wav`).
- **Real-time progress (`1%..99%`) without false positives**: notifies only when percentage strictly advances (`percent > previous`), stores progress separately from unlocks (`100%`), and silently suppresses the initial burst when loading a save (toggleable via **Notify on save load** in `F7`).
- **Full 3-language support**: **Auto** (detects Windows locale), **Português (BR)**, **English**, and **Español** — translates the entire `F7` UI, notifications, and all **55 achievements** (titles and descriptions).
- **Smart modal `F7` panel**:
  - Blocks game clicks, camera, and input while open (`ESC`, `F7`, or clicking outside restores control).
  - Never overlaps other applications outside the game (anchored to the runner window; hides automatically on Alt+Tab).
  - **ACHIEVEMENTS (`X/55`)** tab with filters (**All / Unlocked / Progress / Locked**), Gamerscore/Tier summary, overall bar, timestamps, and mouse/keyboard scrolling.
- **Conflict-free overlay (Win32 Layered + GDI+)**: does not hook `IDXGISwapChain::Present`, avoiding crashes with **DLSS Frame Generation**, **XeSS FG**, **OptiScaler**, and **MFG Unlocker**.

---

## Installation and updates

Close the game. Copy `mods\rage9_ach_notifier.dll` from the ZIP into the active mod loader’s `mods` folder. When building locally use `dist\mods`. Keep your existing INI, icons and sounds.

Tequila uses the same mod folder in classic and native modes. For vodka-continued and Suspect, check the loader for the selected mode. Each mode needs an in-game test.

### Pause menu

For **Start → Achievements**, install the matching DLL in `mods/` and `gtavi_achievements.asi` in `plugins/` under the same runner. Restart the game. This optional plugin targets [VISE 1.2.0](https://github.com/letilav0/VISE/tree/v1.2.0) with a free top-level pause slot. The Luau script alone only adds Settings shortcuts.

The native page groups the 55 achievements by unlock status. Focus an item to see its description, progress and Gamerscore. If the page API is unavailable the button opens the F7 list. Without VISE, use F7. Native registration and page creation have been tested with a simulated host. In-game verification is pending.

For automatic game language and the extra Settings shortcuts, copy `scripts/gtavi_notifier.luau` into the VISE scripts folder next to `lib/`. Keep the filename. The pause button and list use the F7 language preference. Auto uses the game language with the script, otherwise the Windows language. Supported languages are English, Portuguese and Spanish.

Check `vise.log` for `[GTAVI] Achievements (ok)` in English. If the DLL is missing or outdated, the plugin logs `Waiting for matching notifier DLL`.

### How to use
1. *(Optional)* To display custom artwork in notifications and the list, place square `1.png` through `55.png` images in `mods\icons\` (not included in this repository).
2. Launch the game normally and press **`F7`** (rebindable in Settings) in gameplay to:
   - Choose **Maré**, **Mirage**, **Radio 99**, **Xbox Series**, **PS5**, or **Steam**;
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

Build outputs

- `dist\mods\rage9_ach_notifier.dll`
- `dist\plugins\gtavi_achievements.asi`
