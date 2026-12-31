# Changelog

## 1.4.1
- Fixed the achievement preview card in **Start → Achievements** appearing before the native pause screen finished loading by adding a 3-second cooldown before showing the focused card.
- Improved pause menu focus tracking and tab switching synchronization between `gtavi_achievements.asi` and `rage9_ach_notifier.dll` (including unit tests in `tests/pause_test.cpp`).

## 1.4.0
- Changed the default in-game overlay hotkey from `F7` to `F2` (still rebindable in Settings) and updated the VISE pause fallback to match.
- Native **Start → Achievements** pause menu page (`plugins\gtavi_achievements.asi`, VISE 1.2.0+) now sorts unlocked and locked achievements **rarest-first** (Mythic/Platinum → Rare/Gold → Silver → Bronze), highlights rare achievements, and shows a live preview card with the real achievement icon, active platform badge, and golden highlight while browsing.
- Added rare-first sorting and golden highlight cards to the `F2` Achievements list as well.
- 6 customizable notification styles (`Maré`, `Mirage`, `Radio 99`, `Xbox Series`, `PlayStation 5`, `Steam`) with synthesized 44.1 kHz audio and optional `.wav` overrides, plus `scripts\gtavi_notifier.luau` for automatic game language detection and Settings shortcuts.
- Fixed root folder detection for runners executing inside `native\` or `bin\` subfolders and ensured new unlock notifications trigger immediately when saved progress already exists.
