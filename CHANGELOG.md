# Changelog

## 1.0.0
- Standalone C++17 DLL (`rage9_ach_notifier.dll`) with zero external dependencies and Win32 Layered + GDI+ overlay (DLSS FG / OptiScaler safe).
- 4 customizable 2026 notification styles (**Vice Neon**, **Xbox Series**, **PlayStation 5**, and **Steam**) with `EaseOutCubic` animations and synthesized 44.1 kHz PCM audio (plus optional `.wav` overrides).
- Modal in-game overlay (`F7` by default, rebindable in Settings) with style selector, language switcher (Auto / PT-BR / EN / ES), test button, and full 55-achievement tracker with filters.
- Real-time progress tracking (`1%..99%`) without false positives, silent save-load burst suppression, and `rage9-achievements-events.json` export compatible with Playnite Local Achievements.
