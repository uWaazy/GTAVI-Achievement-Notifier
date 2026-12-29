#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <cstdio>
#include <cstring>
#include "vise/game_ui.hpp"
#include "menu_api.h"

namespace {
const vise_host_api_v1* host;
vise_gameui_api_v1 ui{};
vise_handle_t entry{}, tick{};
HMODULE notifier;
ReadCatalog readCatalog;
OpenAchievements openOverlay;
int language;
uint32_t page;
double elapsed;
bool reported;

struct Labels { const char *title, *earned, *locked; };
constexpr Labels labels[] = {
    {}, {"Conquistas", "Desbloqueadas", "Bloqueadas"},
    {"Achievements", "Unlocked", "Locked"}, {"Logros", "Desbloqueados", "Bloqueados"}
};

vise_str_view_t view(const char* s) { return {s, std::strlen(s)}; }

void logStatus(const char* message, vise_status_t status) {
    char text[180];
    std::snprintf(text, sizeof(text), "[GTAVI] %s (%s)", message, vise_status_name(status));
    host->log(host->ctx, status == VISE_OK ? VISE_LOG_INFO : VISE_LOG_WARN, view(text));
}

void destroyPage() {
    if (page) ui.settings_page_destroy(ui.ctx, page);
    page = 0;
}

vise_status_t showCatalog(const MenuCatalog& catalog, const Labels& strings) {
    if (!ui.settings_page_open) return VISE_ERR_NOT_SUPPORTED;
    destroyPage();
    auto status = ui.settings_page_create(ui.ctx, strings.title, &page);
    if (status != VISE_OK) return status;
    int count = 0, score = 0, total = 0;
    for (const auto& item : catalog.items) {
        total += item.score;
        if (item.unlocked) { ++count; score += item.score; }
    }
    char summary[80];
    std::snprintf(summary, sizeof(summary), "%d / 55     |     %d / %d G", count, score, total);
    for (int group = 0; group < 2; ++group) {
        const bool earned = group == 0;
        if ((earned && !count) || (!earned && count == 55)) continue;
        uint32_t tab = 0, section = 0;
        status = ui.settings_page_tab_add(ui.ctx, page, earned ? strings.earned : strings.locked, &tab);
        if (status != VISE_OK) return status;
        status = ui.settings_page_section_add(ui.ctx, tab, summary, &section);
        if (status != VISE_OK) return status;
        for (const auto& item : catalog.items) {
            if (item.unlocked != earned) continue;
            char help[512];
            std::snprintf(help, sizeof(help), "%d G   |   %u%%   |   %s", item.score, item.percent, item.description);
            vise_gameui_settings_row_desc_v1 row{};
            row.size = sizeof(row);
            row.kind = VISE_SETTINGS_ROW_ACTION;
            row.label = item.title;
            row.help = help;
            uint32_t id = 0;
            status = ui.settings_page_row_add(ui.ctx, section, &row, &id);
            if (status != VISE_OK) return status;
        }
    }
    return ui.settings_page_open(ui.ctx, page);
}

int32_t VISE_CALL selectEntry(void*, vise_handle_t) {
    MenuCatalog catalog{};
    const auto code = readCatalog(&catalog);
    if (code < 1 || code > 3) return 0;
    const auto status = showCatalog(catalog, labels[code]);
    if (status != VISE_OK) {
        destroyPage();
        logStatus("Native page unavailable, opening F2 achievements", status);
        openOverlay();
    } else logStatus("Native achievements page requested", status);
    return 1;
}

void VISE_CALL update(void*, double dt) {
    elapsed += dt;
    if (elapsed < (entry.id ? 1.0 : 2.0)) return;
    elapsed = 0;
    if (!notifier) {
        HMODULE module = nullptr;
        if (GetModuleHandleExW(0, L"rage9_ach_notifier.dll", &module)) {
            readCatalog = reinterpret_cast<ReadCatalog>(GetProcAddress(module, "GTAVI_ReadCatalogV1"));
            openOverlay = reinterpret_cast<OpenAchievements>(GetProcAddress(module, "GTAVI_OpenAchievementsV1"));
            if (readCatalog && openOverlay) notifier = module;
            else FreeLibrary(module);
        }
        if (!notifier) {
            if (!reported) logStatus("Waiting for matching notifier DLL", VISE_ERR_NOT_FOUND);
            reported = true;
            return;
        }
        reported = false;
    }
    const int code = readCatalog(nullptr);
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
    *info = {sizeof(*info), 1, 5, view("GTAVI Achievements"), view("1.3.0"), view("uWaazy")};
    host = api;
    using GetUI = int (VISE_CALL *)(void*, uint32_t);
    auto core = GetModuleHandleW(L"vise_core.dll");
    auto getUI = core ? reinterpret_cast<GetUI>(GetProcAddress(core, "vise_core_get_gameui_api")) : nullptr;
    if (!getUI || !getUI(&ui, sizeof(ui)) || ui.version != VISE_GAMEUI_API_VERSION ||
        ui.size < offsetof(vise_gameui_api_v1, settings_page_is_open) || !ui.ctx ||
        !ui.settings_page_create || !ui.settings_page_destroy || !ui.settings_page_tab_add ||
        !ui.settings_page_section_add || !ui.settings_page_row_add) ui = {};
    elapsed = 2;
    return api->register_tick(api->ctx, update, nullptr, &tick);
}

VISE_PLUGIN_SHUTDOWN(const vise_host_api_v1* api) {
    if (tick.id) api->unregister_tick(api->ctx, tick);
    if (entry.id) api->unregister_pause_entry(api->ctx, entry);
    destroyPage();
    if (notifier) FreeLibrary(notifier);
    notifier = nullptr;
    tick = entry = {};
    language = 0;
    reported = false;
}
