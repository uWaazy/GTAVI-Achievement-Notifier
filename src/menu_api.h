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

struct MenuAchievementV2 {
    int id;
    const char* title;
    const char* description;
    const char* timestamp;
    uint32_t percent;
    int score;
    int tier;
    bool unlocked;
    bool isRare;
    bool isMythic;
};

struct MenuCatalogV2 {
    int activeStyle;
    MenuAchievementV2 items[55];
};

// A null output queries the active language. Text is owned by the notifier DLL.
using ReadCatalog = int (__cdecl *)(MenuCatalog*);
using ReadCatalogV2 = int (__cdecl *)(MenuCatalogV2*);
using OpenAchievements = void (__cdecl *)();
using SetPauseFocus = void (__cdecl *)(int achievementId);
