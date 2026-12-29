# Changelog

## 1.4.0
- Changed the default in-game overlay hotkey from `F7` to `F2` (still rebindable in Settings) and updated the VISE pause fallback to match.
- Native **Start → Achievements** pause menu page via optional `plugins\gtavi_achievements.asi` (VISE 1.2.0+) grouping all 55 achievements by status with descriptions, progress, and Gamerscore, plus `scripts\gtavi_notifier.luau` for automatic game language detection and Settings shortcuts.
- 6 customizable notification styles (`Maré`, `Mirage`, `Radio 99`, `Xbox Series`, `PlayStation 5`, `Steam`) with synthesized 44.1 kHz audio and optional `.wav` overrides.
- Fixed root folder detection for runners executing inside `native\` or `bin\` subfolders and ensured new unlock notifications trigger immediately when saved progress already exists.
