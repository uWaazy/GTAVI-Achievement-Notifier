#include <cassert>
#include "../src/main.cpp"
#include "../src/vise_pause.cpp"
static vise_pause_entry_desc_v1 registered;
static int rows, tabs, pages, removed, failAt;
static bool ready;
static int32_t calls;
int main(){
    InitializeCriticalSection(&g_lock);
    vise_host_api_v1 h{};
    vise_plugin_info_v1 info{};
    h.size=sizeof(h); h.abi_major=1; h.abi_minor=4;
    assert(vise_plugin_init(&h,&info)==VISE_ERR_ABI_MISMATCH);
    h.abi_minor=11;
    h.log=[](void*,vise_log_level_t,vise_str_view_t s){puts(s.data);};
    h.register_tick=[](void*,vise_tick_fn fn,void*,vise_handle_t* out){assert(fn==update); *out={1,1};return VISE_OK;};
    h.unregister_tick=[](void*,vise_handle_t){return VISE_OK;};
    h.register_pause_entry=[](void*,const vise_pause_entry_desc_v1* d,vise_handle_t* out){
        assert(d->flags==VISE_PAUSE_ENTRY_FLAG_TOP_LEVEL && d->on_select);
        if(!ready)return VISE_ERR_UNAVAILABLE;
        registered=*d;*out={4,1};return VISE_OK;
    };
    h.unregister_pause_entry=[](void*,vise_handle_t){removed++;return VISE_OK;};
    assert(vise_plugin_init(&h,&info)==VISE_OK);
    update(nullptr,3);assert(!entry.id);
    notifier=GetModuleHandleW(nullptr);readCatalog=GTAVI_ReadCatalogV1;openOverlay=GTAVI_OpenAchievementsV1;
    g_menuLanguage=LangMode::PtBr;
    update(nullptr,3);assert(!entry.id);
    ready=true;update(nullptr,3);assert(entry.id && !strcmp(registered.label.data,"Conquistas"));
    assert(registered.on_select(nullptr,entry)==1 && g_openAchievements.exchange(false));
    ui.settings_page_create=[](void*,const char*,uint32_t* id){*id=1;pages++;rows=tabs=0;return VISE_OK;};
    ui.settings_page_destroy=[](void*,uint32_t){pages--;return VISE_OK;};
    ui.settings_page_tab_add=[](void*,uint32_t,const char*,uint32_t* id){*id=++tabs;return VISE_OK;};
    ui.settings_page_section_add=[](void*,uint32_t,const char* text,uint32_t* id){assert(strstr(text,"/ 55"));*id=1;return VISE_OK;};
    ui.settings_page_row_add=[](void*,uint32_t,const vise_gameui_settings_row_desc_v1* d,uint32_t* id){
        assert(d->label && *d->label && d->help && strstr(d->help," G ") && d->kind==VISE_SETTINGS_ROW_ACTION);
        *id=++rows;
        if(rows==failAt)return VISE_ERR_OUT_OF_MEMORY;
        return VISE_OK;
    };
    ui.settings_page_open=[](void*,uint32_t){assert(pages==1&&rows==55);calls++;return VISE_OK;};
    registered.on_select(nullptr,entry);assert(tabs==1&&calls==1);
    g_unlocks.push_back({"1",kCatalog[1].name,""});
    g_progress.push_back({"2",kCatalog[2].name,66,""});
    MenuCatalog c{};
    assert(readCatalog(&c)==1&&c.items[0].unlocked&&c.items[1].percent==66&&!strcmp(c.items[0].title,"Igualzinho ao Para\u00edso"));
    registered.on_select(nullptr,entry);assert(tabs==2&&calls==2);
    g_menuLanguage=LangMode::Es;update(nullptr,2);assert(!strcmp(registered.label.data,"Logros"));
    failAt=32;registered.on_select(nullptr,entry);assert(!pages&&g_openAchievements.exchange(false));
    failAt=0;g_menuLanguage=LangMode::En;update(nullptr,2);assert(!strcmp(registered.label.data,"Achievements"));
    for(int i=2;i<=55;i++)g_unlocks.push_back({std::to_string(i),kCatalog[i].name,""});
    registered.on_select(nullptr,entry);assert(calls==3&&tabs==1);
    notifier=nullptr;vise_plugin_shutdown(&h);assert(!pages&&removed==3);
    DeleteCriticalSection(&g_lock);
    puts("PASS");
}