#pragma once
#include <cstdint>

struct MenuAchievement {
    const char* title;
    const char* description;
    uint32_t percent;
    int score;
    bool unlocked;
};

struct MenuCatalog {
    MenuAchievement items[55];
};

// A null output queries the active language. Text is owned by the notifier DLL.
using ReadCatalog = int (__cdecl *)(MenuCatalog*);
using OpenAchievements = void (__cdecl *)();
