#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <vector>
#include "vise/game_ui.hpp"
#include "menu_api.h"

namespace {
const vise_host_api_v1* host;
vise_gameui_api_v1 ui{};
vise_handle_t entry{}, tick{};
HMODULE notifier;
ReadCatalog readCatalog;
ReadCatalogV2 readCatalogV2;
OpenAchievements openOverlay;
SetPauseFocus setPauseFocus;
int language;
uint32_t page;
double elapsed;
double focusElapsed;
bool reported;
int lastFocusedAchId;

struct RowBinding {
    uint32_t rowId;
    int achId;
};
std::vector<RowBinding> pageRows;

struct Labels {
    const char *title, *earned, *locked, *rareTag, *mythicTag, *goldTag, *platTag;
};
constexpr Labels labels[] = {
    {},
    {"Conquistas", "Desbloqueadas", "Bloqueadas", "RARA", "M\xC3\x8DTICA", "OURO", "PLATINA"},
    {"Achievements", "Unlocked", "Locked", "RARE", "MYTHIC", "GOLD", "PLATINUM"},
    {"Logros", "Desbloqueados", "Bloqueados", "RARO", "M\xC3\x8DTICO", "ORO", "PLATINO"}
};

const char* styleLabel(int style) {
    switch (style) {
        case 0: return "XBOX SERIES";
        case 1: return "PS5";
        case 2: return "STEAM";
        case 3: return "MAR\xC3\x89";
        case 4: return "MIRAGE";
        case 5: return "RADIO 99";
        default: return "GTAVI";
    }
}

vise_str_view_t view(const char* s) { return {s, std::strlen(s)}; }

void logStatus(const char* message, vise_status_t status) {
    char text[180];
    std::snprintf(text, sizeof(text), "[GTAVI] %s (%s)", message, vise_status_name(status));
    host->log(host->ctx, status == VISE_OK ? VISE_LOG_INFO : VISE_LOG_WARN, view(text));
}

void clearPauseFocus() {
    if (lastFocusedAchId != 0 && setPauseFocus) {
        setPauseFocus(0);
    }
    lastFocusedAchId = 0;
}

void destroyPage() {
    clearPauseFocus();
    pageRows.clear();
    if (page) ui.settings_page_destroy(ui.ctx, page);
    page = 0;
}

int findAchForRow(uint32_t rowId) {
    for (const auto& b : pageRows) {
        if (b.rowId == rowId) return b.achId;
    }
    return 0;
}

vise_status_t showCatalog(const MenuCatalogV2& catalog, const Labels& strings) {
    if (!ui.settings_page_open) return VISE_ERR_NOT_SUPPORTED;
    destroyPage();
    auto status = ui.settings_page_create(ui.ctx, strings.title, &page);
    if (status != VISE_OK) return status;

    int count = 0, score = 0, total = 0;
    for (const auto& item : catalog.items) {
        total += item.score;
        if (item.unlocked) { ++count; score += item.score; }
    }
    char summary[112];
    std::snprintf(summary, sizeof(summary), "%s     |     %d / 55     |     %d / %d G",
        styleLabel(catalog.activeStyle), count, score, total);

    const bool isPs5 = (catalog.activeStyle == 1);
    for (int group = 0; group < 2; ++group) {
        const bool earned = (group == 0);
        if ((earned && !count) || (!earned && count == 55)) continue;
        uint32_t tab = 0, section = 0;
        status = ui.settings_page_tab_add(ui.ctx, page, earned ? strings.earned : strings.locked, &tab);
        if (status != VISE_OK) return status;
        status = ui.settings_page_section_add(ui.ctx, tab, summary, &section);
        if (status != VISE_OK) return status;

        std::vector<const MenuAchievementV2*> sorted;
        sorted.reserve(55);
        for (const auto& item : catalog.items) {
            if (item.unlocked == earned) sorted.push_back(&item);
        }
        std::stable_sort(sorted.begin(), sorted.end(), [](const MenuAchievementV2* a, const MenuAchievementV2* b) {
            if (a->isMythic != b->isMythic) return a->isMythic > b->isMythic;
            if (a->isRare != b->isRare) return a->isRare > b->isRare;
            if (a->tier != b->tier) return a->tier > b->tier;
            if (a->score != b->score) return a->score > b->score;
            if (a->percent != b->percent) return a->percent > b->percent;
            return a->id < b->id;
        });

        for (const auto* item : sorted) {
            char labelBuf[255];
            if (item->isMythic) {
                std::snprintf(labelBuf, sizeof(labelBuf), "\xE2\x98\x85 [%s] %s",
                    isPs5 ? strings.platTag : strings.mythicTag, item->title);
            } else if (item->isRare) {
                std::snprintf(labelBuf, sizeof(labelBuf), "\xE2\x97\x86 [%s] %s",
                    isPs5 ? strings.goldTag : strings.rareTag, item->title);
            } else {
                std::snprintf(labelBuf, sizeof(labelBuf), "%s", item->title);
            }

            char help[512];
            if (item->isMythic || item->isRare) {
                std::snprintf(help, sizeof(help), "[%s]   |   %d G   |   %u%%   |   %s",
                    item->isMythic ? (isPs5 ? strings.platTag : strings.mythicTag)
                                   : (isPs5 ? strings.goldTag : strings.rareTag),
                    item->score, item->percent, item->description);
            } else {
                std::snprintf(help, sizeof(help), "%d G   |   %u%%   |   %s",
                    item->score, item->percent, item->description);
            }

            vise_gameui_settings_row_desc_v1 row{};
            row.size = sizeof(row);
            row.kind = VISE_SETTINGS_ROW_ACTION;
            row.label = labelBuf;
            row.help = help;
            uint32_t id = 0;
            status = ui.settings_page_row_add(ui.ctx, section, &row, &id);
            if (status != VISE_OK) return status;
            pageRows.push_back({id, item->id});
        }
    }
    return ui.settings_page_open(ui.ctx, page);
}

int32_t VISE_CALL selectEntry(void*, vise_handle_t) {
    MenuCatalogV2 catalog{};
    int code = 0;
    if (readCatalogV2) {
        code = readCatalogV2(&catalog);
    } else if (readCatalog) {
        MenuCatalog v1{};
        code = readCatalog(&v1);
        catalog.activeStyle = 3;
        for (int i = 0; i < 55; ++i) {
            auto& d = catalog.items[i];
            d.id = i + 1;
            d.title = v1.items[i].title;
            d.description = v1.items[i].description;
            d.timestamp = "";
            d.percent = v1.items[i].percent;
            d.score = v1.items[i].score;
            d.tier = (d.score >= 90) ? 2 : (d.score >= 30 ? 1 : 0);
            d.unlocked = v1.items[i].unlocked;
            d.isMythic = (d.id == 55);
            d.isRare = (d.isMythic || d.score >= 90);
        }
    }
    if (code < 1 || code > 3) return 0;
    const auto status = showCatalog(catalog, labels[code]);
    if (status != VISE_OK) {
        destroyPage();
        logStatus("Native page unavailable, opening F2 achievements", status);
        openOverlay();
    } else {
        logStatus("Native achievements page requested", status);
        if (!pageRows.empty() && setPauseFocus) {
            lastFocusedAchId = pageRows.front().achId;
            setPauseFocus(lastFocusedAchId);
        }
    }
    return 1;
}

void VISE_CALL update(void*, double dt) {
    if (page && setPauseFocus && ui.settings_page_is_open && ui.settings_page_get_focused_row) {
        focusElapsed += dt;
        if (focusElapsed >= 0.08) {
            focusElapsed = 0;
            int32_t open = 0;
            if (ui.settings_page_is_open(ui.ctx, page, &open) == VISE_OK && open) {
                uint32_t focusedRow = 0;
                if (ui.settings_page_get_focused_row(ui.ctx, page, &focusedRow) == VISE_OK) {
                    int achId = findAchForRow(focusedRow);
                    if (achId != 0 && achId != lastFocusedAchId) {
                        lastFocusedAchId = achId;
                        setPauseFocus(achId);
                    }
                }
            } else {
                clearPauseFocus();
            }
        }
    }

    elapsed += dt;
    if (elapsed < (entry.id ? 1.0 : 2.0)) return;
    elapsed = 0;
    if (!notifier) {
        HMODULE module = nullptr;
        if (GetModuleHandleExW(0, L"rage9_ach_notifier.dll", &module)) {
            readCatalog = reinterpret_cast<ReadCatalog>(GetProcAddress(module, "GTAVI_ReadCatalogV1"));
            readCatalogV2 = reinterpret_cast<ReadCatalogV2>(GetProcAddress(module, "GTAVI_ReadCatalogV2"));
            openOverlay = reinterpret_cast<OpenAchievements>(GetProcAddress(module, "GTAVI_OpenAchievementsV1"));
            setPauseFocus = reinterpret_cast<SetPauseFocus>(GetProcAddress(module, "GTAVI_SetPauseFocusV1"));
            if ((readCatalog || readCatalogV2) && openOverlay) notifier = module;
            else FreeLibrary(module);
        }
        if (!notifier) {
            if (!reported) logStatus("Waiting for matching notifier DLL", VISE_ERR_NOT_FOUND);
            reported = true;
            return;
        }
        reported = false;
    }
    const int code = readCatalogV2 ? readCatalogV2(nullptr) : readCatalog(nullptr);
    if (code < 1 || code > 3 || code == language) return;
    if (entry.id) {
        if (host->unregister_pause_entry(host->ctx, entry) != VISE_OK) return;
        entry = {};
        language = 0;
    }
    vise_pause_entry_desc_v1 desc{};
    desc.size = sizeof(desc);
    desc.flags = VISE_PAUSE_ENTRY_FLAG_TOP_LEVEL;
    desc.label = view(labels[code].title);
    desc.on_select = selectEntry;
    auto status = host->register_pause_entry(host->ctx, &desc, &entry);
    if (status != VISE_OK) {
        if (!reported) logStatus("Top-level pause registration failed", status);
        reported = true;
        return;
    }
    language = code;
    reported = false;
    logStatus(labels[code].title, status);
}
} // namespace

VISE_PLUGIN_ENTRY(const vise_host_api_v1* api, vise_plugin_info_v1* info) {
    if (!api || !info || api->size < offsetof(vise_host_api_v1, set_pause_page_active) ||
        api->abi_major != 1 || api->abi_minor < 5) return VISE_ERR_ABI_MISMATCH;
    if (!api->register_pause_entry || !api->unregister_pause_entry ||
        !api->register_tick || !api->unregister_tick || !api->log) return VISE_ERR_NOT_SUPPORTED;
    *info = {sizeof(*info), 1, 5, view("GTAVI Achievements"), view("1.4.0"), view("uWaazy")};
    host = api;
    using GetUI = int (VISE_CALL *)(void*, uint32_t);
    auto core = GetModuleHandleW(L"vise_core.dll");
    auto getUI = core ? reinterpret_cast<GetUI>(GetProcAddress(core, "vise_core_get_gameui_api")) : nullptr;
    if (!getUI || !getUI(&ui, sizeof(ui)) || ui.version != VISE_GAMEUI_API_VERSION ||
        ui.size < offsetof(vise_gameui_api_v1, settings_page_is_open) || !ui.ctx ||
        !ui.settings_page_create || !ui.settings_page_destroy || !ui.settings_page_tab_add ||
        !ui.settings_page_section_add || !ui.settings_page_row_add) ui = {};
    elapsed = 2;
    focusElapsed = 0;
    lastFocusedAchId = 0;
    return api->register_tick(api->ctx, update, nullptr, &tick);
}

VISE_PLUGIN_SHUTDOWN(const vise_host_api_v1* api) {
    if (tick.id) api->unregister_tick(api->ctx, tick);
    if (entry.id) api->unregister_pause_entry(api->ctx, entry);
    destroyPage();
    if (notifier) FreeLibrary(notifier);
    notifier = nullptr;
    readCatalog = nullptr;
    readCatalogV2 = nullptr;
    openOverlay = nullptr;
    setPauseFocus = nullptr;
    tick = entry = {};
    language = 0;
    reported = false;
}
