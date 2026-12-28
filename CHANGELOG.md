# Changelog

## 1.3.0

### Features

- Open **Achievements** directly from the main pause menu with the optional VISE plugin. The native page groups all 55 achievements by unlock status and shows descriptions, progress and Gamerscore.
- Use the F7 language preference for the pause button and catalog in English, Brazilian Portuguese or Spanish. If the native page is unavailable, the button opens the F7 achievement list.

### Fixes

- Show new unlock notifications immediately when the notifier loads existing achievement or progress records at startup.
- Find saved progress, icons and sounds in the runner's root folder when the game runs from a `native` or `bin` subfolder.

## 1.2.0
- Added an optional GTAVI Achievement Notifier section in Pause → Settings for VISE hosts that expose native settings rows. Its two switches open the existing settings and achievement panels.
- The optional adapter follows the game's interface language for Portuguese, English and Spanish. Manual F7 preferences take priority in the overlay.
- Updated the display name to GTAVI Achievement Notifier. Existing DLL, configuration, log and Playnite event filenames stay compatible.

## 1.1.0
- Added 3 original **GTAVI** notification themes selectable in `F7` (`Maré` as default, `Mirage`, and `Radio 99`), each with normal, rare, and mythic colorways plus custom 44.1 kHz synthesized audio and `.wav` overrides.
- Reorganized the `F7` Settings style selector into a 2x3 grid (`Maré`, `Mirage`, `Radio 99`, `Xbox Series`, `PS5`, `Steam`).

## 1.0.0
- Standalone C++17 DLL (`rage9_ach_notifier.dll`) with zero external dependencies and Win32 Layered + GDI+ overlay (DLSS FG / OptiScaler safe).
- 4 customizable 2026 notification styles (**Vice Neon**, **Xbox Series**, **PlayStation 5**, and **Steam**) with `EaseOutCubic` animations and synthesized 44.1 kHz PCM audio (plus optional `.wav` overrides).
- Modal in-game overlay (`F7` by default, rebindable in Settings) with style selector, language switcher (Auto / PT-BR / EN / ES), test button, and full 55-achievement tracker with filters.
- Real-time progress tracking (`1%..99%`) without false positives, silent save-load burst suppression, and `rage9-achievements-events.json` export compatible with Playnite Local Achievements.
