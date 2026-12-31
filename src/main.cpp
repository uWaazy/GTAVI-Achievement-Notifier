#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <psapi.h>
#include <objidl.h>
#include <gdiplus.h>
#include <mmsystem.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cmath>
#include <string>
#include <vector>
#include <deque>
#include <algorithm>
#include "pause_menu.h"
#include "menu_api.h"
#include <atomic>

#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")
#pragma comment(lib, "gdiplus.lib")
#pragma comment(lib, "psapi.lib")
#pragma comment(lib, "winmm.lib")

namespace {

enum class PlatformStyle : int {
    XboxSeries = 0,
    PlayStation5 = 1,
    Steam = 2,
    Mare = 3,
    Mirage = 4,
    Radio99 = 5
};

enum class TrophyTier : int {
    Bronze = 0,
    Silver = 1,
    Gold = 2,
    Platinum = 3
};

struct AchievementMeta {
    const char* name;
    const char* desc;
    const char* namePt;
    const char* descPt;
    const char* nameEs;
    const char* descEs;
    int gamerscore;
    TrophyTier tier;
};

static const AchievementMeta kCatalog[56] = {
    { nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, 0, TrophyTier::Bronze },
    { "Just Like Paradise", "Complete Gone Fishing.",
      "Igualzinho ao Paraíso", "Conclua Hora de Pescar.",
      "Igual que el paraíso", "Completa De pesca.", 15, TrophyTier::Bronze },
    { "Paradise Lost", "Complete Chapter 1.",
      "Paraíso Perdido", "Conclua o Capítulo 1.",
      "Paraíso perdido", "Completa el Capítulo 1.", 15, TrophyTier::Bronze },
    { "T**s Ass Drug Money", "Complete Chapter 2.",
      "Dinheiro Sujo do Tráfico", "Conclua o Capítulo 2.",
      "Dinero sucio de la droga", "Completa el Capítulo 2.", 15, TrophyTier::Bronze },
    { "Vice City, Baby!", "Complete Chapter 3.",
      "Vice City, Bebê!", "Conclua o Capítulo 3.",
      "¡Vice City, cariño!", "Completa el Capítulo 3.", 15, TrophyTier::Bronze },
    { "Top Of The World, Ma", "Complete Chapter 4.",
      "No Topo do Mundo, Mãe", "Conclua o Capítulo 4.",
      "En la cima del mundo, mamá", "Completa el Capítulo 4.", 30, TrophyTier::Silver },
    { "You Gotta Know When to Get Off", "Complete the final mission.",
      "Tem que Saber a Hora de Parar", "Conclua a missão final.",
      "Hay que saber cuándo bajar", "Completa la misión final.", 90, TrophyTier::Gold },
    { "Trust", "Complete Breakfast Run.",
      "Confiança", "Conclua Corrida do Café.",
      "Confianza", "Completa Desayuno exprés.", 15, TrophyTier::Bronze },
    { "Break the Bank", "Complete The Cartel Heist.",
      "Quebrando a Banca", "Conclua O Golpe do Cartel.",
      "Romper la banca", "Completa El golpe del cártel.", 15, TrophyTier::Bronze },
    { "Family Matters", "Complete Child's Play.",
      "Assuntos de Família", "Conclua Brincadeira de Criança.",
      "Asuntos de familia", "Completa Juego de niños.", 15, TrophyTier::Bronze },
    { "DWNFALL", "Complete Headliners.",
      "QUEDA LIVRE", "Conclua Atrações Principais.",
      "CAÍDA EN PICADO", "Completa Cabezas de cartel.", 15, TrophyTier::Bronze },
    { "Hi-Jacked", "Complete VCIA Takedown.",
      "Sequestro Aéreo", "Conclua Queda no VCIA.",
      "Secuestro aéreo", "Completa Asalto al VCIA.", 15, TrophyTier::Bronze },
    { "Snow Storm", "Complete Operation Savage Glory.",
      "Tempestade de Neve", "Conclua Operação Glória Selvagem.",
      "Tormenta de nieve", "Completa Operación Gloria Salvaje.", 15, TrophyTier::Bronze },
    { "A Long Road", "Attain 100% Completion.",
      "Uma Longa Estrada", "Alcance 100% de conclusão.",
      "Un largo camino", "Alcanza el 100 % de progreso.", 90, TrophyTier::Gold },
    { "Cunning Stunts", "Complete 250 Stunts.",
      "Manobras Insanas", "Conclua 250 manobras.",
      "Acrobacias temerarias", "Completa 250 acrobacias.", 30, TrophyTier::Silver },
    { "Master of None", "Try each type of activity once.",
      "Pau pra Toda Obra", "Experimente cada tipo de atividade uma vez.",
      "Aprendiz de todo", "Prueba cada tipo de actividad una vez.", 15, TrophyTier::Bronze },
    { "The Shootist", "Earn a gold medal in all Shooting Range challenges.",
      "O Atirador", "Ganhe medalha de ouro em todos os desafios do estande de tiro.",
      "El tirador", "Consigue oro en todos los desafíos de la galería de tiro.", 30, TrophyTier::Silver },
    { "Top Fun", "Win a Top Fun Drone Race at every location.",
      "Diversão nas Alturas", "Vença uma Corrida de Drones Top Fun em todos os locais.",
      "Diversión en las alturas", "Gana una carrera de drones Top Fun en cada ubicación.", 30, TrophyTier::Silver },
    { "Earn Cash, Not Kudos", "Win 20 different races.",
      "Grana, Não Aplausos", "Vença 20 corridas diferentes.",
      "Dinero, no aplausos", "Gana 20 carreras diferentes.", 30, TrophyTier::Silver },
    { "Baited My Tackle", "Beat Cal in a fishing challenge.",
      "Caiu na Isca", "Vença Cal em um desafio de pesca.",
      "Picó el anzuelo", "Derrota a Cal en un desafío de pesca.", 15, TrophyTier::Bronze },
    { "Stick Fiddler", "Complete an arcade game.",
      "Rei do Fliperama", "Conclua um jogo de fliperama.",
      "Rey de las recreativas", "Completa un juego arcade.", 90, TrophyTier::Gold },
    { "Road to Rehabilitation", "Complete the final mission for Andy.",
      "Caminho da Reabilitação", "Conclua a missão final de Andy.",
      "Camino a la rehabilitación", "Completa la misión final de Andy.", 15, TrophyTier::Bronze },
    { "This Was No Boat Accident", "Complete the final mission for Kenton.",
      "Não Foi um Acidente de Barco", "Conclua a missão final de Kenton.",
      "No fue un accidente de barco", "Completa la misión final de Kenton.", 15, TrophyTier::Bronze },
    { "The Lone Rider", "Complete the final mission for Billy.",
      "O Cavaleiro Solitário", "Conclua a missão final de Billy.",
      "El jinete solitario", "Completa la misión final de Billy.", 15, TrophyTier::Bronze },
    { "Strangers & Freaks", "Complete 8 mission strands for strangers.",
      "Estranhos e Doidos", "Conclua 8 séries de missões de estranhos.",
      "Extraños y locos", "Completa 8 cadenas de misiones de extraños.", 30, TrophyTier::Silver },
    { "Supply & Demand", "Complete the final mission for Randy.",
      "Oferta e Procura", "Conclua a missão final de Randy.",
      "Oferta y demanda", "Completa la misión final de Randy.", 15, TrophyTier::Bronze },
    { "Spin On This!", "Complete the final mission for Tyrone.",
      "Gira Nessa!", "Conclua a missão final de Tyrone.",
      "¡Gira sobre esto!", "Completa la misión final de Tyrone.", 15, TrophyTier::Bronze },
    { "Positive Mental Attitude", "Meditate at every spot across Leonida.",
      "Mente Positiva", "Medite em todos os pontos de Leonida.",
      "Actitud mental positiva", "Medita en todos los puntos de Leonida.", 15, TrophyTier::Bronze },
    { "Fair Game", "Hunt a unique animal for Bret.",
      "Caça Justa", "Cace um animal único para Bret.",
      "Caza justa", "Caza un animal único para Bret.", 15, TrophyTier::Bronze },
    { "Don't Touch My Deck", "Complete 3 Collectible Card sets.",
      "Não Mexe no Meu Baralho", "Complete 3 conjuntos de cartas colecionáveis.",
      "No toques mi mazo", "Completa 3 colecciones de cartas.", 15, TrophyTier::Bronze },
    { "You WAiNKer!", "WAiNK It at 100 locations.",
      "Mestre do WAiNK!", "Use o WAiNK em 100 locais.",
      "¡Maestro del WAiNK!", "Usa WAiNK en 100 ubicaciones.", 15, TrophyTier::Bronze },
    { "One Last Thing", "Complete 50 Challenges.",
      "Só Mais Uma Coisa", "Conclua 50 desafios.",
      "Una última cosa", "Completa 50 desafíos.", 30, TrophyTier::Silver },
    { "Hot Together", "Lose a 4 star Wanted Level with your partner.",
      "Pegando Fogo Juntos", "Despiste um nível de procurado de 4 estrelas com seu par.",
      "En llamas juntos", "Pierde un nivel de búsqueda de 4 estrellas con tu pareja.", 15, TrophyTier::Bronze },
    { "Retail Therapy", "Rob 3 shops back-to-back with your partner.",
      "Terapia de Compras", "Assalte 3 lojas seguidas com seu par.",
      "Terapia de compras", "Atraca 3 tiendas seguidas con tu pareja.", 15, TrophyTier::Bronze },
    { "Whip It Good", "Discover 100 vehicles.",
      "Garagem de Respeito", "Descubra 100 veículos.",
      "A todo gas", "Descubre 100 vehículos.", 15, TrophyTier::Bronze },
    { "Gunslinger", "Take down 5 enemies in a single Combat Focus.",
      "Pistoleiro", "Abata 5 inimigos em um único Foco de Combate.",
      "Pistolero", "Elimina a 5 enemigos en un solo Enfoque de combate.", 15, TrophyTier::Bronze },
    { "Catch Me If You Can", "Make an unscheduled departure at VCIA.",
      "Prenda-me Se For Capaz", "Faça uma decolagem não autorizada no VCIA.",
      "Atrápame si puedes", "Realiza una salida no programada en el VCIA.", 15, TrophyTier::Bronze },
    { "Challenging Tank", "Kinda hot in these Rhinos.",
      "Blindagem Pesada", "Meio quente dentro desses Rhinos.",
      "Tanque desafiante", "Hace calor dentro de estos Rhinos.", 15, TrophyTier::Bronze },
    { "Sneakthief", "Rob a jewelry store without being detected.",
      "Ladrão Silencioso", "Assalte uma joalheria sem ser detectado.",
      "Ladrón sigiloso", "Atraca una joyería sin ser detectado.", 15, TrophyTier::Bronze },
    { "Maximum Withdrawal", "Rob 5 Bank Vaults and escape.",
      "Saque Máximo", "Assalte 5 cofres de banco e escape.",
      "Retiro máximo", "Atraca 5 bóvedas bancarias y escapa.", 15, TrophyTier::Bronze },
    { "A Classic Blitz Play", "Rob an Armored Truck and escape.",
      "Um Clássico Golpe Relâmpago", "Assalte um carro-forte e escape.",
      "Un clásico golpe relámpago", "Atraca un furgón blindado y escapa.", 15, TrophyTier::Bronze },
    { "The Goodtime State", "Explore all of Leonida.",
      "O Estado da Boa Vida", "Explore toda Leonida.",
      "El estado de la buena vida", "Explora toda Leonida.", 15, TrophyTier::Bronze },
    { "Pest Control", "Rob an Illegal Operation belonging to each gang.",
      "Controle de Pragas", "Assalte uma operação ilegal de cada gangue.",
      "Control de plagas", "Atraca una operación ilegal de cada banda.", 15, TrophyTier::Bronze },
    { "In The Beginning...", "Enjoy a cocktail with a view on Ocean Beach.",
      "No Princípio...", "Aproveite um drinque com vista em Ocean Beach.",
      "Al principio...", "Disfruta de un cóctel con vistas en Ocean Beach.", 15, TrophyTier::Bronze },
    { "Capital Offense", "Smash your way out of a vehicle showroom.",
      "Crime Capital", "Saia arrebentando de uma concessionária.",
      "Delito capital", "Sal destrozando un concesionario de vehículos.", 15, TrophyTier::Bronze },
    { "Let's Go Bowling", "Follow-through at the Kolt & Associates' bowling alley.",
      "Bora Jogar Boliche", "Mande ver na pista de boliche da Kolt & Associates.",
      "Vamos a los bolos", "Remata en la bolera de Kolt & Associates.", 15, TrophyTier::Bronze },
    { "Personal Best", "A partnership with mass appeal.",
      "Recorde Pessoal", "Uma parceria de grande apelo.",
      "Marca personal", "Una alianza con gran atractivo.", 15, TrophyTier::Bronze },
    { "Actions Speak Louder", "Choices made (for better or worse).",
      "Ações Falam Mais Alto", "Escolhas feitas (para o bem ou para o mal).",
      "Los hechos hablan más alto", "Decisiones tomadas (para bien o para mal).", 15, TrophyTier::Bronze },
    { "Bad Luck, I Guess", "Second time's the charm.",
      "Azar, Eu Acho", "Na segunda vez vai.",
      "Mala suerte, supongo", "A la segunda va la vencida.", 15, TrophyTier::Bronze },
    { "The Truth Is Out There", "What the hell just happened?",
      "A Verdade Está Lá Fora", "Que diabos acabou de acontecer?",
      "La verdad está ahí fuera", "¿Qué demonios acaba de pasar?", 15, TrophyTier::Bronze },
    { "Ten Pin", "Bowl 'em over with a melee drive-by.",
      "Strike Perfeito", "Derrube geral com um golpe corpo a corpo do veículo.",
      "Pleno de bolos", "Arrasa con un golpe cuerpo a cuerpo desde el vehículo.", 15, TrophyTier::Bronze },
    { "Dime on the Dollar", "Earn $250,000 laundering Marked Bills.",
      "Lavagem Pesada", "Ganhe $250.000 lavando notas marcadas.",
      "Centavo por dólar", "Gana $250,000 lavando billetes marcados.", 30, TrophyTier::Silver },
    { "Treat Yo Self", "Spend $100,000 across all shops.",
      "Se Dê um Mimo", "Gaste $100.000 em todas as lojas.",
      "Date un capricho", "Gasta $100,000 entre todas las tiendas.", 15, TrophyTier::Bronze },
    { "Little Boxes", "Purchase all garage properties.",
      "Caixinhas de Luxo", "Compre todas as garagens.",
      "Cajitas pequeñas", "Compra todos los garajes.", 15, TrophyTier::Bronze },
    { "On the Spot", "Register 10 vehicles to the Scooter Bros app.",
      "Na Hora Certa", "Cadastre 10 veículos no aplicativo Scooter Bros.",
      "En el acto", "Registra 10 vehículos en la app Scooter Bros.", 15, TrophyTier::Bronze },
    { "Vice Got a Price!", "Congratulations! You're a Leonida Legend.",
      "Vice Tem Seu Preço!", "Parabéns! Você é uma Lenda de Leonida.",
      "¡Vice tiene un precio!", "¡Felicidades! Eres una leyenda de Leonida.", 0, TrophyTier::Platinum }
};

struct UnlockRecord {
    std::string id;
    std::string name;
    std::string timestamp;
};

struct ProgressRecord {
    std::string id;
    std::string name;
    uint32_t percent;
    std::string updatedAt;
};

struct ToastItem {
    std::string id;
    int numericId;
    std::string title;
    std::string subtitle;
    int gamerscore;
    TrophyTier tier;
    bool isRare;
    bool isMythic;
    bool isProgress;
    uint32_t progressPercent;
    int unlockedCount;
    int totalCount;
};

constexpr int kDefaultToggleKey = VK_F2;

struct Config {
    PlatformStyle style = PlatformStyle::Mare;
    LangMode lang = LangMode::Auto;
    bool playSound = true;
    bool showProgress = true;
    bool notifyOnLoad = false;
    int durationMs = 5400;
    int toggleKey = kDefaultToggleKey;
};

using WriteAchievementFn = void(__fastcall*)(void* taskPtr);
static WriteAchievementFn g_origWriteAchievement = nullptr;
static CRITICAL_SECTION g_lock;
static HINSTANCE g_hModule = nullptr;
static std::string g_exeDir;
static std::string g_parentDir;
static std::string g_iniPath;
static std::string g_logPath;
static std::string g_soundsDir;
static std::string g_iconsDir;
static Gdiplus::Bitmap* g_iconCache[56]{};
static bool g_iconTried[56]{};
static Config g_cfg;
static PauseMenu g_pauseMenu;
static std::atomic<LangMode> g_menuLanguage{LangMode::Auto};
static std::atomic<bool> g_openAchievements{false};
static std::atomic<ULONGLONG> g_pauseFocus{0};

static int CurrentPauseFocus() {
    const ULONGLONG snapshot = g_pauseFocus.load();
    return GetTickCount64() - (snapshot >> 8) <= 180 ? static_cast<int>(snapshot & 255) : 0;
}
static std::vector<UnlockRecord> g_unlocks;
static std::vector<ProgressRecord> g_progress;
static std::deque<ToastItem> g_toastQueue;
static std::vector<uint8_t> g_activeWavBuf;
static HWND g_configHwnd = nullptr;
static HWND g_backdropHwnd = nullptr;
static HWND g_toastHwnd = nullptr;
static HWND g_pauseCardHwnd = nullptr;
static HWND g_gameHwnd = nullptr;
static bool g_gameDisabledByOverlay = false;
static volatile LONG g_running = 1;
static int g_testCycle = 0;

// Tracks initial save-load achievement burst so it syncs to JSON silently by default
static bool g_startupSyncFinished = false;
static bool g_hadEmptyUnlocksAtBoot = true;
static DWORD g_firstSyncEventTick = 0;
static DWORD g_lastSyncEventTick = 0;

static LangMode DetectSystemLang() {
    LANGID lid = GetUserDefaultUILanguage();
    WORD primary = PRIMARYLANGID(lid);
    if (primary == LANG_PORTUGUESE) return LangMode::PtBr;
    if (primary == LANG_SPANISH) return LangMode::Es;
    return LangMode::En;
}

static LangMode EffectiveLang() {
    if (g_cfg.lang == LangMode::Auto) {
        const auto game = g_pauseMenu.Language();
        return game == LangMode::Auto ? DetectSystemLang() : game;
    }
    return g_cfg.lang;
}

static const wchar_t* LText(const wchar_t* pt, const wchar_t* en, const wchar_t* es) {
    switch (EffectiveLang()) {
        case LangMode::PtBr: return pt;
        case LangMode::Es: return es;
        default: return en;
    }
}

static const char* CatalogName(int id, LangMode language = EffectiveLang()) {
    if (id < 1 || id > 55 || !kCatalog[id].name) return "";
    switch (language) {
        case LangMode::PtBr: return kCatalog[id].namePt ? kCatalog[id].namePt : kCatalog[id].name;
        case LangMode::Es: return kCatalog[id].nameEs ? kCatalog[id].nameEs : kCatalog[id].name;
        default: return kCatalog[id].name;
    }
}

static const char* CatalogDesc(int id, LangMode language = EffectiveLang()) {
    if (id < 1 || id > 55) return "";
    switch (language) {
        case LangMode::PtBr: return kCatalog[id].descPt ? kCatalog[id].descPt : (kCatalog[id].desc ? kCatalog[id].desc : "");
        case LangMode::Es: return kCatalog[id].descEs ? kCatalog[id].descEs : (kCatalog[id].desc ? kCatalog[id].desc : "");
        default: return kCatalog[id].desc ? kCatalog[id].desc : "";
    }
}

static std::string GetUtcIso8601() {
    SYSTEMTIME st{};
    GetSystemTime(&st);
    char buf[64];
    std::snprintf(buf, sizeof(buf), "%04u-%02u-%02uT%02u:%02u:%02uZ",
        st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond);
    return buf;
}

static std::wstring Utf8ToWide(const std::string& s) {
    if (s.empty()) return L"";
    int n = MultiByteToWideChar(CP_UTF8, 0, s.c_str(), static_cast<int>(s.size()), nullptr, 0);
    if (n <= 0) return L"";
    std::wstring w(static_cast<size_t>(n), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s.c_str(), static_cast<int>(s.size()), &w[0], n);
    return w;
}

static void LogLine(const char* msg) {
    if (g_logPath.empty()) return;
    FILE* f = nullptr;
    if (fopen_s(&f, g_logPath.c_str(), "ab") == 0 && f) {
        std::string ts = GetUtcIso8601();
        std::fprintf(f, "[%s] %s\r\n", ts.c_str(), msg);
        std::fclose(f);
    }
}

static void LoadConfig() {
    if (g_iniPath.empty()) return;
    int s = GetPrivateProfileIntA("Notifier", "Style", static_cast<int>(PlatformStyle::Mare), g_iniPath.c_str());
    if (s < 0 || s > 5) s = static_cast<int>(PlatformStyle::Mare);
    g_cfg.style = static_cast<PlatformStyle>(s);
    int l = GetPrivateProfileIntA("Notifier", "Language", 0, g_iniPath.c_str());
    if (l < 0 || l > 3) l = 0;
    g_cfg.lang = static_cast<LangMode>(l);
    g_cfg.playSound = GetPrivateProfileIntA("Notifier", "Sound", 1, g_iniPath.c_str()) != 0;
    g_cfg.showProgress = GetPrivateProfileIntA("Notifier", "ShowProgress", 1, g_iniPath.c_str()) != 0;
    g_cfg.notifyOnLoad = GetPrivateProfileIntA("Notifier", "NotifyOnLoad", 0, g_iniPath.c_str()) != 0;
    int dur = GetPrivateProfileIntA("Notifier", "DurationMs", 5400, g_iniPath.c_str());
    g_cfg.durationMs = std::max(2500, std::min(12000, dur));
    int tk = GetPrivateProfileIntA("Notifier", "ToggleKey", kDefaultToggleKey, g_iniPath.c_str());
    if (tk < 0x08 || tk > 0xFE || tk == VK_ESCAPE) tk = kDefaultToggleKey;
    g_cfg.toggleKey = tk;
}

static void SaveConfig() {
    if (g_iniPath.empty()) return;
    char buf[32];
    std::snprintf(buf, sizeof(buf), "%d", static_cast<int>(g_cfg.style));
    WritePrivateProfileStringA("Notifier", "Style", buf, g_iniPath.c_str());
    std::snprintf(buf, sizeof(buf), "%d", static_cast<int>(g_cfg.lang));
    WritePrivateProfileStringA("Notifier", "Language", buf, g_iniPath.c_str());
    WritePrivateProfileStringA("Notifier", "Sound", g_cfg.playSound ? "1" : "0", g_iniPath.c_str());
    WritePrivateProfileStringA("Notifier", "ShowProgress", g_cfg.showProgress ? "1" : "0", g_iniPath.c_str());
    WritePrivateProfileStringA("Notifier", "NotifyOnLoad", g_cfg.notifyOnLoad ? "1" : "0", g_iniPath.c_str());
    std::snprintf(buf, sizeof(buf), "%d", g_cfg.durationMs);
    WritePrivateProfileStringA("Notifier", "DurationMs", buf, g_iniPath.c_str());
    std::snprintf(buf, sizeof(buf), "%d", g_cfg.toggleKey);
    WritePrivateProfileStringA("Notifier", "ToggleKey", buf, g_iniPath.c_str());
}

static std::wstring VkToKeyName(int vk) {
    if (vk >= VK_F1 && vk <= VK_F12) {
        wchar_t b[16];
        std::swprintf(b, 16, L"F%d", (vk - VK_F1) + 1);
        return b;
    }
    switch (vk) {
        case VK_INSERT: return L"INS";
        case VK_DELETE: return L"DEL";
        case VK_HOME: return L"HOME";
        case VK_END: return L"END";
        case VK_PRIOR: return L"PGUP";
        case VK_NEXT: return L"PGDN";
        case VK_PAUSE: return L"PAUSE";
        case VK_TAB: return L"TAB";
        case VK_OEM_3: return L"`";
        default: break;
    }
    UINT scan = MapVirtualKeyW(static_cast<UINT>(vk), MAPVK_VK_TO_VSC);
    if (scan != 0) {
        wchar_t nameBuf[32]{};
        if (GetKeyNameTextW(static_cast<LONG>(scan << 16), nameBuf, 32) > 0) {
            return nameBuf;
        }
    }
    wchar_t hexBuf[16];
    std::swprintf(hexBuf, 16, L"0x%02X", vk);
    return hexBuf;
}

// Synthesizes crisp 16-bit 44.1 kHz PCM WAV chimes in memory per platform & rarity
struct ToneNote {
    float startSec;
    float durSec;
    float freqHz;
    float amp;
    float harmonicMix;
};

static std::vector<uint8_t> BuildChimeWav(const std::vector<ToneNote>& notes, float totalSec) {
    constexpr uint32_t sampleRate = 44100;
    uint32_t numSamples = static_cast<uint32_t>(totalSec * sampleRate);
    std::vector<float> mix(numSamples, 0.0f);
    constexpr float kTwoPi = 6.28318530718f;

    for (const auto& n : notes) {
        uint32_t s0 = static_cast<uint32_t>(n.startSec * sampleRate);
        uint32_t len = static_cast<uint32_t>(n.durSec * sampleRate);
        for (uint32_t i = 0; i < len && (s0 + i) < numSamples; ++i) {
            float t = static_cast<float>(i) / static_cast<float>(sampleRate);
            float attack = std::min(1.0f, t / 0.008f);
            float decay = std::exp(-t * (4.2f / std::max(0.15f, n.durSec)));
            float env = attack * decay;
            float w = std::sin(kTwoPi * n.freqHz * t)
                    + n.harmonicMix * std::sin(kTwoPi * n.freqHz * 2.0f * t)
                    + (n.harmonicMix * 0.45f) * std::sin(kTwoPi * n.freqHz * 3.0f * t);
            mix[s0 + i] += w * env * n.amp;
        }
    }

    uint32_t dataBytes = numSamples * 2;
    std::vector<uint8_t> wav(44 + dataBytes, 0);
    std::memcpy(wav.data() + 0, "RIFF", 4);
    uint32_t chunkSize = 36 + dataBytes;
    std::memcpy(wav.data() + 4, &chunkSize, 4);
    std::memcpy(wav.data() + 8, "WAVEfmt ", 8);
    uint32_t fmtSize = 16;
    uint16_t audioFmt = 1;
    uint16_t channels = 1;
    uint32_t byteRate = sampleRate * 2;
    uint16_t blockAlign = 2;
    uint16_t bitsPerSample = 16;
    std::memcpy(wav.data() + 16, &fmtSize, 4);
    std::memcpy(wav.data() + 20, &audioFmt, 2);
    std::memcpy(wav.data() + 22, &channels, 2);
    std::memcpy(wav.data() + 24, &sampleRate, 4);
    std::memcpy(wav.data() + 28, &byteRate, 4);
    std::memcpy(wav.data() + 32, &blockAlign, 2);
    std::memcpy(wav.data() + 34, &bitsPerSample, 2);
    std::memcpy(wav.data() + 36, "data", 4);
    std::memcpy(wav.data() + 40, &dataBytes, 4);

    auto* pcm = reinterpret_cast<int16_t*>(wav.data() + 44);
    for (uint32_t i = 0; i < numSamples; ++i) {
        float v = std::max(-0.95f, std::min(0.95f, mix[i]));
        pcm[i] = static_cast<int16_t>(v * 30000.0f);
    }
    return wav;
}

static void PlayPlatformUnlockSound(PlatformStyle style, TrophyTier tier, bool isRare, bool isProgress) {
    if (!g_cfg.playSound) return;

    if (!g_soundsDir.empty()) {
        std::vector<std::string> candidates;
        if (isProgress) {
            candidates.push_back(g_soundsDir + "\\progress.wav");
        } else if (style == PlatformStyle::XboxSeries) {
            if (isRare) candidates.push_back(g_soundsDir + "\\xbox_rare.wav");
            candidates.push_back(g_soundsDir + "\\xbox.wav");
        } else if (style == PlatformStyle::PlayStation5) {
            if (tier == TrophyTier::Platinum) candidates.push_back(g_soundsDir + "\\ps5_platinum.wav");
            if (tier == TrophyTier::Gold || isRare) candidates.push_back(g_soundsDir + "\\ps5_gold.wav");
            candidates.push_back(g_soundsDir + "\\ps5.wav");
        } else if (style == PlatformStyle::Mare) {
            if (tier == TrophyTier::Platinum) candidates.push_back(g_soundsDir + "\\mare_mythic.wav");
            if (isRare) candidates.push_back(g_soundsDir + "\\mare_rare.wav");
            candidates.push_back(g_soundsDir + "\\mare.wav");
        } else if (style == PlatformStyle::Mirage) {
            if (tier == TrophyTier::Platinum) candidates.push_back(g_soundsDir + "\\mirage_mythic.wav");
            if (isRare) candidates.push_back(g_soundsDir + "\\mirage_rare.wav");
            candidates.push_back(g_soundsDir + "\\mirage.wav");
        } else if (style == PlatformStyle::Radio99) {
            if (tier == TrophyTier::Platinum) candidates.push_back(g_soundsDir + "\\radio_mythic.wav");
            if (isRare) candidates.push_back(g_soundsDir + "\\radio_rare.wav");
            candidates.push_back(g_soundsDir + "\\radio.wav");
        } else {
            if (isRare) candidates.push_back(g_soundsDir + "\\steam_rare.wav");
            candidates.push_back(g_soundsDir + "\\steam.wav");
        }
        for (const auto& path : candidates) {
            if (GetFileAttributesA(path.c_str()) != INVALID_FILE_ATTRIBUTES) {
                PlaySoundA(path.c_str(), nullptr, SND_FILENAME | SND_ASYNC);
                return;
            }
        }
    }

    std::vector<ToneNote> notes;
    float totalSec = 0.95f;
    if (isProgress) {
        totalSec = 0.35f;
        notes = {
            { 0.00f, 0.24f, 880.00f, 0.16f, 0.15f }
        };
    } else if (style == PlatformStyle::XboxSeries) {
        if (isRare) {
            // Xbox Rare Diamond: rich resonant ascending chord with shimmer
            totalSec = 1.45f;
            notes = {
                { 0.00f, 0.70f, 587.33f, 0.30f, 0.35f }, // D5
                { 0.08f, 0.75f, 739.99f, 0.30f, 0.35f }, // F#5
                { 0.16f, 0.85f, 880.00f, 0.32f, 0.40f }, // A5
                { 0.25f, 1.10f, 1174.66f, 0.34f, 0.45f } // D6
            };
        } else {
            // Xbox Series standard pop-chime
            totalSec = 0.95f;
            notes = {
                { 0.00f, 0.42f, 739.99f, 0.32f, 0.30f }, // F#5
                { 0.11f, 0.78f, 987.77f, 0.36f, 0.35f }  // B5
            };
        }
    } else if (style == PlatformStyle::PlayStation5) {
        if (tier == TrophyTier::Platinum || tier == TrophyTier::Gold || isRare) {
            // PS5 Gold / Platinum sparkling bell fanfare
            totalSec = 1.35f;
            notes = {
                { 0.00f, 0.50f, 783.99f, 0.28f, 0.40f },  // G5
                { 0.09f, 0.65f, 1046.50f, 0.30f, 0.45f }, // C6
                { 0.18f, 0.85f, 1318.51f, 0.32f, 0.50f }, // E6
                { 0.28f, 1.00f, 1567.98f, 0.30f, 0.45f }  // G6
            };
        } else {
            // PS5 Bronze / Silver crisp metallic ding
            totalSec = 0.90f;
            notes = {
                { 0.00f, 0.65f, 1046.50f, 0.34f, 0.50f },
                { 0.04f, 0.78f, 1567.98f, 0.26f, 0.40f }
            };
        }
    } else if (style == PlatformStyle::Mare) {
        if (tier == TrophyTier::Platinum || isRare) {
            totalSec = 1.65f;
            notes = {
                { 0.00f, 0.72f, 220.00f, 0.24f, 0.25f },
                { 0.07f, 0.76f, 329.63f, 0.24f, 0.28f },
                { 0.14f, 0.85f, 493.88f, 0.26f, 0.30f },
                { 0.22f, 1.05f, 554.37f, 0.28f, 0.34f },
                { 0.32f, 1.25f, 1108.73f, 0.22f, 0.36f }
            };
        } else {
            totalSec = 1.28f;
            notes = {
                { 0.00f, 0.58f, 220.00f, 0.25f, 0.24f },
                { 0.07f, 0.65f, 329.63f, 0.26f, 0.26f },
                { 0.14f, 0.85f, 493.88f, 0.26f, 0.28f },
                { 0.22f, 0.96f, 554.37f, 0.24f, 0.30f }
            };
        }
    } else if (style == PlatformStyle::Mirage) {
        if (tier == TrophyTier::Platinum || isRare) {
            totalSec = 1.75f;
            notes = {
                { 0.00f, 0.68f, 523.25f, 0.22f, 0.52f },
                { 0.05f, 0.76f, 783.99f, 0.24f, 0.54f },
                { 0.10f, 0.88f, 987.77f, 0.26f, 0.56f },
                { 0.16f, 1.05f, 1174.66f, 0.28f, 0.58f },
                { 0.25f, 1.35f, 1567.98f, 0.22f, 0.50f }
            };
        } else {
            totalSec = 1.35f;
            notes = {
                { 0.00f, 0.58f, 523.25f, 0.24f, 0.48f },
                { 0.05f, 0.68f, 783.99f, 0.25f, 0.50f },
                { 0.10f, 0.88f, 987.77f, 0.26f, 0.52f },
                { 0.16f, 1.05f, 1174.66f, 0.24f, 0.46f }
            };
        }
    } else if (style == PlatformStyle::Radio99) {
        if (tier == TrophyTier::Platinum || isRare) {
            totalSec = 1.38f;
            notes = {
                { 0.00f, 0.06f, 1950.0f, 0.16f, 0.15f },
                { 0.04f, 0.06f, 1480.0f, 0.14f, 0.15f },
                { 0.08f, 0.52f, 523.25f, 0.25f, 0.44f },
                { 0.15f, 0.64f, 659.25f, 0.26f, 0.46f },
                { 0.22f, 0.82f, 783.99f, 0.28f, 0.48f },
                { 0.30f, 0.96f, 1046.50f, 0.24f, 0.42f }
            };
        } else {
            totalSec = 1.12f;
            notes = {
                { 0.00f, 0.05f, 1950.0f, 0.15f, 0.15f },
                { 0.04f, 0.05f, 1480.0f, 0.13f, 0.15f },
                { 0.07f, 0.48f, 523.25f, 0.24f, 0.40f },
                { 0.14f, 0.58f, 440.00f, 0.24f, 0.42f },
                { 0.21f, 0.72f, 349.23f, 0.24f, 0.42f }
            };
        }
    } else {
        if (isRare) {
            // Steam Rare golden 3-tone chime
            totalSec = 1.10f;
            notes = {
                { 0.00f, 0.35f, 783.99f, 0.28f, 0.22f },  // G5
                { 0.10f, 0.40f, 987.77f, 0.28f, 0.25f },  // B5
                { 0.20f, 0.75f, 1174.66f, 0.32f, 0.30f }  // D6
            };
        } else {
            // Steam standard soft two-tone blip
            totalSec = 0.75f;
            notes = {
                { 0.00f, 0.28f, 783.99f, 0.28f, 0.18f }, // G5
                { 0.11f, 0.52f, 1046.50f, 0.30f, 0.20f } // C6
            };
        }
    }

    g_activeWavBuf = BuildChimeWav(notes, totalSec);
    PlaySoundW(reinterpret_cast<LPCWSTR>(g_activeWavBuf.data()), nullptr, SND_MEMORY | SND_ASYNC);
}

static std::string JsonEscape(const std::string& s) {
    std::string out;
    out.reserve(s.size() + 8);
    for (char c : s) {
        if (c == '\\') out += "\\\\";
        else if (c == '"') out += "\\\"";
        else if (static_cast<unsigned char>(c) >= 0x20) out += c;
    }
    return out;
}

static void LoadExistingUnlocksFromFile(const std::string& path) {
    FILE* f = nullptr;
    if (fopen_s(&f, path.c_str(), "rb") != 0 || !f) return;
    std::fseek(f, 0, SEEK_END);
    long sz = std::ftell(f);
    std::fseek(f, 0, SEEK_SET);
    if (sz <= 0 || sz > 2 * 1024 * 1024) {
        std::fclose(f);
        return;
    }
    std::string content(static_cast<size_t>(sz), '\0');
    std::fread(&content[0], 1, static_cast<size_t>(sz), f);
    std::fclose(f);

    auto extractStringField = [&](const std::string& block, const char* key, size_t start, size_t limit) -> std::string {
        std::string needle = std::string("\"") + key + "\"";
        size_t k = block.find(needle, start);
        if (k == std::string::npos || k > limit) return "";
        size_t colon = block.find(':', k + needle.size());
        if (colon == std::string::npos || colon > limit) return "";
        size_t q1 = block.find('"', colon + 1);
        if (q1 == std::string::npos || q1 > limit) return "";
        size_t q2 = block.find('"', q1 + 1);
        if (q2 == std::string::npos || q2 > limit) return "";
        return block.substr(q1 + 1, q2 - q1 - 1);
    };

    auto extractUintField = [&](const std::string& block, const char* key, size_t start, size_t limit) -> uint32_t {
        std::string needle = std::string("\"") + key + "\"";
        size_t k = block.find(needle, start);
        if (k == std::string::npos || k > limit) return 0;
        size_t colon = block.find(':', k + needle.size());
        if (colon == std::string::npos || colon > limit) return 0;
        size_t p = colon + 1;
        while (p < limit && (block[p] == ' ' || block[p] == '\t' || block[p] == '\r' || block[p] == '\n')) ++p;
        if (p >= limit) return 0;
        return static_cast<uint32_t>(std::strtoul(block.c_str() + p, nullptr, 10));
    };

    auto extractArrayBlock = [&](const char* arrayKey) -> std::string {
        std::string needle = std::string("\"") + arrayKey + "\"";
        size_t k = content.find(needle);
        if (k == std::string::npos) return "";
        size_t b1 = content.find('[', k + needle.size());
        if (b1 == std::string::npos) return "";
        size_t b2 = content.find(']', b1 + 1);
        if (b2 == std::string::npos) return "";
        return content.substr(b1 + 1, b2 - b1 - 1);
    };

    std::string unlockedBlock = extractArrayBlock("unlocked");
    size_t pos = 0;
    while ((pos = unlockedBlock.find("\"id\"", pos)) != std::string::npos) {
        size_t endObj = unlockedBlock.find('}', pos);
        if (endObj == std::string::npos) break;

        UnlockRecord rec;
        rec.id = extractStringField(unlockedBlock, "id", pos, endObj);
        rec.name = extractStringField(unlockedBlock, "name", pos, endObj);
        rec.timestamp = extractStringField(unlockedBlock, "timestamp", pos, endObj);
        if (!rec.id.empty() || !rec.name.empty()) {
            bool dup = false;
            for (const auto& ex : g_unlocks) {
                if ((!rec.id.empty() && ex.id == rec.id) || (!rec.name.empty() && ex.name == rec.name)) {
                    dup = true;
                    break;
                }
            }
            if (!dup) g_unlocks.push_back(rec);
        }
        pos = endObj + 1;
    }

    std::string progressBlock = extractArrayBlock("progress");
    pos = 0;
    while ((pos = progressBlock.find("\"id\"", pos)) != std::string::npos) {
        size_t endObj = progressBlock.find('}', pos);
        if (endObj == std::string::npos) break;

        ProgressRecord rec;
        rec.id = extractStringField(progressBlock, "id", pos, endObj);
        rec.name = extractStringField(progressBlock, "name", pos, endObj);
        rec.percent = extractUintField(progressBlock, "percent", pos, endObj);
        rec.updatedAt = extractStringField(progressBlock, "updatedAt", pos, endObj);
        if (!rec.id.empty() && rec.percent > 0 && rec.percent < 100) {
            bool updated = false;
            for (auto& ex : g_progress) {
                if (ex.id == rec.id) {
                    if (rec.percent > ex.percent) {
                        ex.percent = rec.percent;
                        ex.updatedAt = rec.updatedAt;
                    }
                    updated = true;
                    break;
                }
            }
            if (!updated) g_progress.push_back(rec);
        }
        pos = endObj + 1;
    }
}

static void WriteEventsJson(const std::string& dir) {
    if (dir.empty()) return;
    std::string target = dir + "\\rage9-achievements-events.json";
    std::string tmp = target + ".tmp";

    std::string out = "{\n  \"updatedAt\": \"" + GetUtcIso8601() + "\",\n  \"unlocked\": [\n";
    for (size_t i = 0; i < g_unlocks.size(); ++i) {
        const auto& r = g_unlocks[i];
        out += "    { \"id\": \"" + JsonEscape(r.id) +
               "\", \"name\": \"" + JsonEscape(r.name) +
               "\", \"timestamp\": \"" + JsonEscape(r.timestamp) + "\" }";
        if (i + 1 < g_unlocks.size()) out += ",";
        out += "\n";
    }
    out += "  ],\n  \"progress\": [\n";
    for (size_t i = 0; i < g_progress.size(); ++i) {
        const auto& p = g_progress[i];
        out += "    { \"id\": \"" + JsonEscape(p.id) +
               "\", \"name\": \"" + JsonEscape(p.name) +
               "\", \"percent\": " + std::to_string(p.percent) +
               ", \"updatedAt\": \"" + JsonEscape(p.updatedAt) + "\" }";
        if (i + 1 < g_progress.size()) out += ",";
        out += "\n";
    }
    out += "  ]\n}\n";

    FILE* f = nullptr;
    if (fopen_s(&f, tmp.c_str(), "wb") == 0 && f) {
        std::fwrite(out.data(), 1, out.size(), f);
        std::fclose(f);
        MoveFileExA(tmp.c_str(), target.c_str(), MOVEFILE_REPLACE_EXISTING);
    }
}

static void EnqueueToast(const ToastItem& item) {
    EnterCriticalSection(&g_lock);
    g_toastQueue.push_back(item);
    LeaveCriticalSection(&g_lock);
}

static void AddRoundedRect(Gdiplus::GraphicsPath& path, Gdiplus::REAL x, Gdiplus::REAL y, Gdiplus::REAL w, Gdiplus::REAL h, Gdiplus::REAL r);

static Gdiplus::Bitmap* GetAchievementIcon(int numId) {
    if (numId < 1 || numId > 55) return nullptr;
    if (g_iconTried[numId]) return g_iconCache[numId];
    g_iconTried[numId] = true;

    std::vector<std::string> paths;
    char fname[32];
    std::snprintf(fname, sizeof(fname), "\\%d.png", numId);
    if (!g_iconsDir.empty()) paths.push_back(g_iconsDir + fname);
    if (!g_parentDir.empty()) paths.push_back(g_parentDir + "\\mods\\icons" + fname);
    std::snprintf(fname, sizeof(fname), "\\%d.jpg", numId);
    if (!g_iconsDir.empty()) paths.push_back(g_iconsDir + fname);

    for (const auto& p : paths) {
        if (GetFileAttributesA(p.c_str()) != INVALID_FILE_ATTRIBUTES) {
            std::wstring wp = Utf8ToWide(p);
            auto* bmp = new Gdiplus::Bitmap(wp.c_str());
            if (bmp && bmp->GetLastStatus() == Gdiplus::Ok) {
                g_iconCache[numId] = bmp;
                return bmp;
            }
            delete bmp;
        }
    }
    return nullptr;
}

static void ReleaseIconCache() {
    for (int i = 0; i < 56; ++i) {
        delete g_iconCache[i];
        g_iconCache[i] = nullptr;
        g_iconTried[i] = false;
    }
}

static void DrawIconImage(Gdiplus::Graphics& g, Gdiplus::Bitmap* bmp, Gdiplus::REAL x, Gdiplus::REAL y, Gdiplus::REAL w, Gdiplus::REAL h, Gdiplus::REAL radius, bool grayscale, float opacity) {
    if (!bmp) return;
    using namespace Gdiplus;
    GraphicsState st = g.Save();
    g.SetInterpolationMode(InterpolationModeHighQualityBicubic);
    if (radius > 0.0f) {
        GraphicsPath clipP;
        AddRoundedRect(clipP, x, y, w, h, radius);
        g.SetClip(&clipP, CombineModeIntersect);
    }
    ImageAttributes attrs;
    if (grayscale) {
        ColorMatrix cm = {
            0.299f, 0.299f, 0.299f, 0.0f, 0.0f,
            0.587f, 0.587f, 0.587f, 0.0f, 0.0f,
            0.114f, 0.114f, 0.114f, 0.0f, 0.0f,
            0.0f,   0.0f,   0.0f,   opacity, 0.0f,
            0.0f,   0.0f,   0.0f,   0.0f, 1.0f
        };
        attrs.SetColorMatrix(&cm, ColorMatrixFlagsDefault, ColorAdjustTypeBitmap);
    } else if (opacity < 0.99f) {
        ColorMatrix cm = {
            1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
            0.0f, 1.0f, 0.0f, 0.0f, 0.0f,
            0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
            0.0f, 0.0f, 0.0f, opacity, 0.0f,
            0.0f, 0.0f, 0.0f, 0.0f, 1.0f
        };
        attrs.SetColorMatrix(&cm, ColorMatrixFlagsDefault, ColorAdjustTypeBitmap);
    }
    g.DrawImage(bmp, RectF(x, y, w, h), 0.0f, 0.0f, static_cast<REAL>(bmp->GetWidth()), static_cast<REAL>(bmp->GetHeight()), UnitPixel, &attrs);
    g.Restore(st);
}

static void EnqueueTestToast() {
    EnterCriticalSection(&g_lock);
    int cnt = std::max(7, static_cast<int>(g_unlocks.size()));
    LeaveCriticalSection(&g_lock);

    // Cycles through: Normal (100%) -> Progress (40%) -> Rare (Gold/Diamond) -> Mythic/Platinum (100%)
    int mode = g_testCycle++ % 4;
    int idx = (mode == 0) ? 7 : ((mode == 1) ? 14 : ((mode == 2) ? 13 : 55));
    ToastItem t{};
    t.id = std::to_string(idx);
    t.numericId = idx;
    t.title = kCatalog[idx].name;
    t.subtitle = kCatalog[idx].desc;
    t.gamerscore = kCatalog[idx].gamerscore;
    t.tier = kCatalog[idx].tier;
    t.isProgress = (mode == 1);
    t.progressPercent = t.isProgress ? 40u : 100u;
    t.isMythic = (!t.isProgress && t.tier == TrophyTier::Platinum);
    t.isRare = !t.isProgress && (t.isMythic || t.tier == TrophyTier::Gold || t.gamerscore >= 90);
    t.unlockedCount = (mode == 3) ? 55 : cnt;
    t.totalCount = 55;
    EnqueueToast(t);
}

static void RecordAchievementCall(const char* rawId, uint32_t percent) {
    if (!rawId || rawId[0] == '\0') return;
    if (percent == 0u || percent > 100u) return;

    char idBuf[64]{};
    size_t n = 0;
    while (n < sizeof(idBuf) - 1 && rawId[n] != '\0') {
        unsigned char ch = static_cast<unsigned char>(rawId[n]);
        if (ch < 0x20 || ch > 0x7E) break;
        idBuf[n] = static_cast<char>(ch);
        ++n;
    }
    idBuf[n] = '\0';
    if (idBuf[0] == '\0') return;

    std::string idStr(idBuf);
    char* endPtr = nullptr;
    long numId = std::strtol(idStr.c_str(), &endPtr, 10);
    if (!endPtr || *endPtr != '\0' || numId < 1 || numId > 55 || !kCatalog[numId].name) {
        return;
    }

    std::string nameStr = kCatalog[numId].name;
    std::string descStr = kCatalog[numId].desc ? kCatalog[numId].desc : "";
    int gs = kCatalog[numId].gamerscore;
    TrophyTier tier = kCatalog[numId].tier;

    EnterCriticalSection(&g_lock);
    DWORD nowTick = GetTickCount();
    bool suppressToastForLoadSync = false;
    if (!g_startupSyncFinished) {
        if (!g_hadEmptyUnlocksAtBoot) {
            g_startupSyncFinished = true;
        } else if (g_firstSyncEventTick == 0) {
            g_firstSyncEventTick = nowTick;
            g_lastSyncEventTick = nowTick;
            suppressToastForLoadSync = !g_cfg.notifyOnLoad;
        } else if ((nowTick - g_lastSyncEventTick) <= 4500u && (nowTick - g_firstSyncEventTick) <= 25000u) {
            g_lastSyncEventTick = nowTick;
            suppressToastForLoadSync = !g_cfg.notifyOnLoad;
        } else {
            g_startupSyncFinished = true;
        }
    }

    char logBuf[256];
    std::snprintf(logBuf, sizeof(logBuf), "Achievement event: id=%s name='%s' percent=%u%s",
        idStr.c_str(), nameStr.c_str(), percent, suppressToastForLoadSync ? " [sync]" : "");
    LogLine(logBuf);

    bool alreadyUnlocked = false;
    for (const auto& r : g_unlocks) {
        if (r.id == idStr || r.name == nameStr) {
            alreadyUnlocked = true;
            break;
        }
    }

    if (percent >= 100u) {
        if (!alreadyUnlocked) {
            g_unlocks.push_back({ idStr, nameStr, GetUtcIso8601() });
            g_progress.erase(
                std::remove_if(g_progress.begin(), g_progress.end(),
                    [&](const ProgressRecord& p) { return p.id == idStr; }),
                g_progress.end());
            WriteEventsJson(g_exeDir);
            if (!g_parentDir.empty() && g_parentDir != g_exeDir) {
                WriteEventsJson(g_parentDir);
            }
            if (!suppressToastForLoadSync) {
                ToastItem toast{};
                toast.id = idStr;
                toast.numericId = static_cast<int>(numId);
                toast.title = nameStr;
                toast.subtitle = descStr;
                toast.gamerscore = gs;
                toast.tier = tier;
                toast.isProgress = false;
                toast.progressPercent = 100u;
                toast.isMythic = (tier == TrophyTier::Platinum);
                toast.isRare = (toast.isMythic || tier == TrophyTier::Gold || gs >= 90);
                toast.unlockedCount = static_cast<int>(g_unlocks.size());
                toast.totalCount = 55;
                g_toastQueue.push_back(toast);
            }
        }
    } else if (!alreadyUnlocked) {
        uint32_t prevPercent = 0;
        ProgressRecord* existing = nullptr;
        for (auto& p : g_progress) {
            if (p.id == idStr) {
                existing = &p;
                prevPercent = p.percent;
                break;
            }
        }
        if (percent > prevPercent) {
            std::string now = GetUtcIso8601();
            if (existing) {
                existing->percent = percent;
                existing->updatedAt = now;
            } else {
                g_progress.push_back({ idStr, nameStr, percent, now });
            }
            WriteEventsJson(g_exeDir);
            if (!g_parentDir.empty() && g_parentDir != g_exeDir) {
                WriteEventsJson(g_parentDir);
            }
            if (g_cfg.showProgress && !suppressToastForLoadSync) {
                bool mergedQueued = false;
                for (auto& q : g_toastQueue) {
                    if (q.isProgress && q.id == idStr) {
                        q.progressPercent = percent;
                        mergedQueued = true;
                        break;
                    }
                }
                if (!mergedQueued) {
                    ToastItem toast{};
                    toast.id = idStr;
                    toast.numericId = static_cast<int>(numId);
                    toast.title = nameStr;
                    toast.subtitle = descStr;
                    toast.gamerscore = gs;
                    toast.tier = tier;
                    toast.isProgress = true;
                    toast.progressPercent = percent;
                    toast.isMythic = false;
                    toast.isRare = false;
                    toast.unlockedCount = static_cast<int>(g_unlocks.size());
                    toast.totalCount = 55;
                    g_toastQueue.push_back(toast);
                }
            }
        }
    }
    LeaveCriticalSection(&g_lock);
}

static bool SafeExtractFields(void* taskPtr, char* outId, size_t outIdSize, uint32_t* outPercent) {
    __try {
        const auto* base = static_cast<const uint8_t*>(taskPtr);
        *outPercent = *reinterpret_cast<const uint32_t*>(base + 0x1B4);
        const char* src = reinterpret_cast<const char*>(base + 0x1BC);
        size_t i = 0;
        for (; i + 1 < outIdSize && src[i] != '\0'; ++i) {
            outId[i] = src[i];
        }
        outId[i] = '\0';
        return i > 0;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}

static void __fastcall HookedWriteAchievementTask(void* taskPtr) {
    if (taskPtr) {
        char idBuf[64]{};
        uint32_t pct = 0;
        if (SafeExtractFields(taskPtr, idBuf, sizeof(idBuf), &pct)) {
            RecordAchievementCall(idBuf, pct);
        }
    }
    if (g_origWriteAchievement) {
        g_origWriteAchievement(taskPtr);
    }
}

static void AddRoundedRect(Gdiplus::GraphicsPath& path, Gdiplus::REAL x, Gdiplus::REAL y, Gdiplus::REAL w, Gdiplus::REAL h, Gdiplus::REAL r) {
    Gdiplus::REAL d = r * 2.0f;
    if (d > w) d = w;
    if (d > h) d = h;
    path.AddArc(x, y, d, d, 180.0f, 90.0f);
    path.AddArc(x + w - d, y, d, d, 270.0f, 90.0f);
    path.AddArc(x + w - d, y + h - d, d, d, 0.0f, 90.0f);
    path.AddArc(x, y + h - d, d, d, 90.0f, 90.0f);
    path.CloseFigure();
}

static float EaseOutCubic(float t) {
    t = std::max(0.0f, std::min(1.0f, t));
    float u = 1.0f - t;
    return 1.0f - u * u * u;
}

static bool IsOurOverlayWindow(HWND h) {
    return h != nullptr && (h == g_toastHwnd || h == g_configHwnd || h == g_backdropHwnd || h == g_pauseCardHwnd);
}

struct EnumGameWinCtx {
    DWORD pid;
    HWND bestHwnd;
    long long bestArea;
};

static BOOL CALLBACK EnumGameWinProc(HWND hwnd, LPARAM lp) {
    auto* ctx = reinterpret_cast<EnumGameWinCtx*>(lp);
    if (IsOurOverlayWindow(hwnd)) return TRUE;
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid != ctx->pid) return TRUE;
    if (!IsWindowVisible(hwnd)) return TRUE;
    RECT rc{};
    if (!GetWindowRect(hwnd, &rc)) return TRUE;
    long long w = rc.right - rc.left;
    long long h = rc.bottom - rc.top;
    if (w < 320 || h < 200) return TRUE;
    long long area = w * h;
    if (area > ctx->bestArea) {
        ctx->bestArea = area;
        ctx->bestHwnd = hwnd;
    }
    return TRUE;
}

static HWND RefreshGameMainWindow() {
    if (g_gameHwnd && IsWindow(g_gameHwnd) && IsWindowVisible(g_gameHwnd)) {
        return g_gameHwnd;
    }
    EnumGameWinCtx ctx{ GetCurrentProcessId(), nullptr, 0 };
    EnumWindows(EnumGameWinProc, reinterpret_cast<LPARAM>(&ctx));
    g_gameHwnd = ctx.bestHwnd;
    return g_gameHwnd;
}

static bool IsGameForeground() {
    HWND game = RefreshGameMainWindow();
    if (!game || IsIconic(game)) return false;
    HWND fg = GetForegroundWindow();
    return (fg == game || fg == g_configHwnd || fg == g_backdropHwnd);
}

static RECT GetGameRect() {
    HWND game = RefreshGameMainWindow();
    RECT rc{};
    if (game && !IsIconic(game) && GetWindowRect(game, &rc) && (rc.right - rc.left) >= 320) {
        return rc;
    }
    rc.left = 0;
    rc.top = 0;
    rc.right = GetSystemMetrics(SM_CXSCREEN);
    rc.bottom = GetSystemMetrics(SM_CYSCREEN);
    return rc;
}

static void SyncOverlayOwners(HWND game) {
    if (!game || !IsWindow(game)) return;
    if (g_toastHwnd) SetWindowLongPtrW(g_toastHwnd, GWLP_HWNDPARENT, reinterpret_cast<LONG_PTR>(game));
    if (g_pauseCardHwnd) SetWindowLongPtrW(g_pauseCardHwnd, GWLP_HWNDPARENT, reinterpret_cast<LONG_PTR>(game));
    if (g_backdropHwnd) SetWindowLongPtrW(g_backdropHwnd, GWLP_HWNDPARENT, reinterpret_cast<LONG_PTR>(game));
    if (g_configHwnd) SetWindowLongPtrW(g_configHwnd, GWLP_HWNDPARENT, reinterpret_cast<LONG_PTR>(g_backdropHwnd ? g_backdropHwnd : game));
}

static bool RenderPauseFocusCard(HWND hwnd, int achId, const RECT& grc) {
    using namespace Gdiplus;
    if (!hwnd || achId < 1 || achId > 55 || !kCatalog[achId].name) return false;
    const float scale = std::min((grc.right - grc.left) / 1920.f, (grc.bottom - grc.top) / 1080.f);
    if (scale <= 0) return false;
    const int W = static_cast<int>(620 * scale);
    const int H = static_cast<int>(176 * scale);

    bool unlocked = false;
    uint32_t pct = 0;
    std::string ts;
    char key[4];
    std::snprintf(key, sizeof(key), "%d", achId);
    EnterCriticalSection(&g_lock);
    for (const auto& u : g_unlocks) {
        if (u.id == key || u.name == kCatalog[achId].name) {
            unlocked = true;
            pct = 100;
            ts = u.timestamp;
            break;
        }
    }
    if (!unlocked) {
        for (const auto& p : g_progress) {
            if (p.id == key) { pct = p.percent; break; }
        }
    }
    LeaveCriticalSection(&g_lock);

    const auto& meta = kCatalog[achId];
    const bool isMythic = (meta.tier == TrophyTier::Platinum);
    const bool isRare = (isMythic || meta.tier == TrophyTier::Gold || meta.gamerscore >= 90);
    Bitmap* artBmp = GetAchievementIcon(achId);

    HDC screenDc = GetDC(nullptr);
    HDC memDc = CreateCompatibleDC(screenDc);
    BITMAPINFO bmi{};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = W;
    bmi.bmiHeader.biHeight = -H;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    void* bits = nullptr;
    HBITMAP bmp = CreateDIBSection(memDc, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!bmp || !bits) {
        if (bmp) DeleteObject(bmp);
        if (memDc) DeleteDC(memDc);
        if (screenDc) ReleaseDC(nullptr, screenDc);
        return false;
    }
    HGDIOBJ oldBmp = SelectObject(memDc, bmp);

    {
        Graphics g(memDc);
        g.SetSmoothingMode(SmoothingModeAntiAlias);
        g.SetTextRenderingHint(TextRenderingHintAntiAliasGridFit);
        g.Clear(Color(0, 0, 0, 0));

        Color platCol(255, 255, 169, 151);
        const wchar_t* platLabel = L"GTAVI \u00B7 MAR\u00C9";
        switch (g_cfg.style) {
            case PlatformStyle::XboxSeries:   platCol = Color(255, 52, 211, 153);  platLabel = L"XBOX SERIES"; break;
            case PlatformStyle::PlayStation5: platCol = Color(255, 96, 165, 250);  platLabel = L"PLAYSTATION 5"; break;
            case PlatformStyle::Steam:        platCol = Color(255, 102, 192, 244); platLabel = L"STEAM"; break;
            case PlatformStyle::Mirage:       platCol = Color(255, 255, 212, 138); platLabel = L"GTAVI \u00B7 MIRAGE"; break;
            case PlatformStyle::Radio99:      platCol = Color(255, 166, 238, 255); platLabel = L"GTAVI \u00B7 RADIO 99"; break;
            default: break;
        }

        g.ScaleTransform(scale, scale);
        g.SetInterpolationMode(InterpolationModeHighQualityBicubic);
        const Color accent = isRare ? Color(255, 255, 212, 126) : platCol;
        GraphicsPath card;
        AddRoundedRect(card, 0, 0, 620, 176, 12);
        LinearGradientBrush shade(PointF(0, 0), PointF(620, 176),
            Color(184, 31, 15, 43), Color(100, 36, 17, 50));
        g.FillPath(&shade, &card);
        const float textX = artBmp ? 180.f : 24.f;
        if (artBmp) {
            DrawIconImage(g, artBmp, 16, 16, 144, 144, 8, false, unlocked ? 1.f : .86f);
            GraphicsPath rim;
            AddRoundedRect(rim, 16, 16, 144, 144, 8);
            Pen edge(accent, 2.f);
            g.DrawPath(&edge, &rim);
        }
        FontFamily family(L"Segoe UI");
        Font tagFont(&family, 18.f, FontStyleBold, UnitPixel);
        Font title(&family, 26.f, FontStyleBold, UnitPixel);
        Font details(&family, 19.f, FontStyleRegular, UnitPixel);
        SolidBrush highlight(accent), white(Color(255, 255, 251, 255));
        StringFormat line;
        line.SetFormatFlags(StringFormatFlagsNoWrap);
        line.SetTrimming(StringTrimmingEllipsisCharacter);
        std::wstring tag = platLabel;
        if (isMythic) tag += LText(L"   /   M\u00cdTICA", L"   /   MYTHIC", L"   /   M\u00cdTICO");
        else if (isRare) tag += LText(L"   /   RARA", L"   /   RARE", L"   /   RARO");
        g.DrawString(tag.c_str(), -1, &tagFont, RectF(textX, 18, 600-textX, 29), &line, &highlight);
        g.DrawString(Utf8ToWide(CatalogName(achId)).c_str(), -1, &title,
            RectF(textX, 51, 600-textX, 41), &line, &white);
        std::wstring status = unlocked ? LText(L"Desbloqueada", L"Unlocked", L"Desbloqueado")
                                       : LText(L"Bloqueada", L"Locked", L"Bloqueado");
        if (unlocked && !ts.empty()) status += L"   /   " + Utf8ToWide(ts.substr(0,10));
        if (!unlocked) status += L"   /   " + std::to_wstring(pct) + L"%";
        g.DrawString(status.c_str(), -1, &details, RectF(textX, 101, 600-textX, 31), &line, &white);
        SolidBrush track(Color(55, 255, 255, 255));
        g.FillRectangle(&track, textX, 146.f, 596.f-textX, 5.f);
        if (pct) g.FillRectangle(&highlight, textX, 146.f, (596.f-textX)*std::min(pct,100u)/100.f, 5.f);
    }

    POINT ptDst{ grc.left + static_cast<LONG>((grc.right-grc.left)*.615f),
                 grc.top + static_cast<LONG>((grc.bottom-grc.top)*.41f) };
    SIZE sz{ W, H };
    POINT ptSrc{ 0, 0 };
    BLENDFUNCTION bf{};
    bf.BlendOp = AC_SRC_OVER;
    bf.SourceConstantAlpha = 255;
    bf.AlphaFormat = AC_SRC_ALPHA;
    const BOOL drawn = UpdateLayeredWindow(hwnd, screenDc, &ptDst, &sz, memDc, &ptSrc, 0, &bf, ULW_ALPHA);

    SelectObject(memDc, oldBmp);
    DeleteObject(bmp);
    DeleteDC(memDc);
    ReleaseDC(nullptr, screenDc);
    return drawn != FALSE;
}

static void RenderToastFrame(HWND hwnd, const ToastItem& item, PlatformStyle style, float alpha, float enterT, float exitT) {
    using namespace Gdiplus;
    int W = 440;
    int H = 96;
    if (style == PlatformStyle::Mare) { W = 540; H = 122; }
    else if (style == PlatformStyle::Mirage) { W = 536; H = 172; }
    else if (style == PlatformStyle::Radio99) { W = 510; H = 114; }
    float eIn = EaseOutCubic(enterT);
    float eOut = EaseOutCubic(exitT);
    Bitmap* artBmp = GetAchievementIcon(item.numericId);

    HDC screenDc = GetDC(nullptr);
    HDC memDc = CreateCompatibleDC(screenDc);
    BITMAPINFO bmi{};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = W;
    bmi.bmiHeader.biHeight = -H;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    void* bits = nullptr;
    HBITMAP bmp = CreateDIBSection(memDc, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
    HGDIOBJ oldBmp = SelectObject(memDc, bmp);

    {
        Graphics g(memDc);
        g.SetSmoothingMode(SmoothingModeAntiAlias);
        g.SetTextRenderingHint(TextRenderingHintAntiAliasGridFit);
        g.Clear(Color(0, 0, 0, 0));

        std::wstring titleW = (item.numericId >= 1 && item.numericId <= 55)
            ? Utf8ToWide(CatalogName(item.numericId))
            : Utf8ToWide(item.title);
        std::wstring subW = (item.numericId >= 1 && item.numericId <= 55)
            ? Utf8ToWide(CatalogDesc(item.numericId))
            : Utf8ToWide(item.subtitle);
        wchar_t counterBuf[32];
        if (item.isProgress) {
            std::swprintf(counterBuf, 32, L"%u%%", item.progressPercent);
        } else {
            std::swprintf(counterBuf, 32, L"%d / %d", item.unlockedCount, item.totalCount);
        }
        float progFrac = std::max(0.0f, std::min(1.0f, static_cast<float>(item.progressPercent) / 100.0f));

        FontFamily fontFam(L"Segoe UI");
        Font fHeader(&fontFam, 11.5f, FontStyleRegular, UnitPixel);
        Font fHeaderBold(&fontFam, 11.0f, FontStyleBold, UnitPixel);
        Font fTitle(&fontFam, 15.0f, FontStyleBold, UnitPixel);
        Font fSub(&fontFam, 11.5f, FontStyleRegular, UnitPixel);
        Font fBadge(&fontFam, 10.5f, FontStyleBold, UnitPixel);
        Font fGIcon(&fontFam, 10.0f, FontStyleBold, UnitPixel);

        StringFormat sfLeft;
        sfLeft.SetTrimming(StringTrimmingEllipsisCharacter);
        sfLeft.SetFormatFlags(StringFormatFlagsNoWrap);
        StringFormat sfRight;
        sfRight.SetAlignment(StringAlignmentFar);
        sfRight.SetFormatFlags(StringFormatFlagsNoWrap);
        StringFormat sfCenter;
        sfCenter.SetAlignment(StringAlignmentCenter);
        sfCenter.SetLineAlignment(StringAlignmentCenter);

        if (style == PlatformStyle::XboxSeries) {
            // Xbox Visual Refresh 2026: pill expands from center emblem, stylized trophy / diamond / mythic + laurel wreath + G badge + real art
            float expand = std::min(1.0f, eIn * (1.0f - eOut * 0.35f));
            float pillW = 74.0f + (W - 12.0f - 74.0f) * expand;
            float pillX = (W - pillW) * 0.5f;

            GraphicsPath pill;
            AddRoundedRect(pill, pillX, 10.0f, pillW, 74.0f, 37.0f);
            Color bgTop = item.isMythic ? Color(248, 56, 36, 78) : (item.isRare ? Color(248, 36, 38, 56) : Color(248, 28, 34, 38));
            Color bgBot = item.isMythic ? Color(250, 26, 18, 42) : (item.isRare ? Color(250, 22, 24, 34) : Color(250, 18, 22, 26));
            LinearGradientBrush bg(PointF(0, 10), PointF(0, 84), bgTop, bgBot);
            g.FillPath(&bg, &pill);

            Color accentCol = item.isMythic ? Color(255, 250, 204, 21) : (item.isRare ? Color(255, 165, 180, 252) : Color(255, 52, 211, 153));
            Color borderCol = item.isMythic ? Color(185, 250, 204, 21) : (item.isRare ? Color(155, 165, 180, 252) : Color(110, 255, 255, 255));
            Pen border(borderCol, item.isRare ? 1.6f : 1.1f);
            g.DrawPath(&border, &pill);

            float cx = pillX + 11.0f;
            float cy = 20.0f;
            if (enterT < 1.0f) {
                float ringExpand = enterT * 10.0f;
                BYTE ringAlpha = static_cast<BYTE>((1.0f - enterT) * 170.0f);
                Pen pulsePen(Color(ringAlpha, accentCol.GetR(), accentCol.GetG(), accentCol.GetB()), 2.4f);
                g.DrawEllipse(&pulsePen, cx - ringExpand, cy - ringExpand, 54.0f + ringExpand * 2.0f, 54.0f + ringExpand * 2.0f);
            }

            if (item.isProgress) {
                SolidBrush progCircleBg(Color(255, 24, 32, 36));
                g.FillEllipse(&progCircleBg, cx, cy, 54.0f, 54.0f);
                Pen trackPen(Color(75, 255, 255, 255), 4.0f);
                g.DrawEllipse(&trackPen, cx + 4.0f, cy + 4.0f, 46.0f, 46.0f);
                Pen arcPen(Color(255, 34, 194, 34), 4.0f);
                g.DrawArc(&arcPen, cx + 4.0f, cy + 4.0f, 46.0f, 46.0f, -90.0f, 360.0f * progFrac);
                SolidBrush pctBr(Color(255, 240, 248, 240));
                g.DrawString(counterBuf, -1, &fBadge, RectF(cx, cy, 54.0f, 54.0f), &sfCenter, &pctBr);
            } else {
                // Dark emblem disc with laurel arcs (Xbox 2026 refresh)
                SolidBrush discBr(item.isMythic ? Color(255, 68, 42, 92) : (item.isRare ? Color(255, 44, 46, 74) : Color(255, 20, 52, 42)));
                g.FillEllipse(&discBr, cx, cy, 54.0f, 54.0f);
                Pen rimPen(accentCol, 1.8f);
                g.DrawEllipse(&rimPen, cx + 1.0f, cy + 1.0f, 52.0f, 52.0f);
                // Laurel wreath arcs at bottom
                Pen laurelPen(accentCol, 2.6f);
                g.DrawArc(&laurelPen, cx + 5.0f, cy + 6.0f, 44.0f, 44.0f, 22.0f, 56.0f);
                g.DrawArc(&laurelPen, cx + 5.0f, cy + 6.0f, 44.0f, 44.0f, 102.0f, 56.0f);

                if (item.isMythic) {
                    // Mythic (100% completion): golden radiant star/diamond crown
                    PointF star[8] = {
                        PointF(cx + 27.0f, cy + 10.0f), PointF(cx + 31.5f, cy + 21.5f),
                        PointF(cx + 42.0f, cy + 26.0f), PointF(cx + 31.5f, cy + 30.5f),
                        PointF(cx + 27.0f, cy + 42.0f), PointF(cx + 22.5f, cy + 30.5f),
                        PointF(cx + 12.0f, cy + 26.0f), PointF(cx + 22.5f, cy + 21.5f)
                    };
                    SolidBrush mythicBr(Color(255, 253, 224, 71));
                    g.FillPolygon(&mythicBr, star, 8);
                } else if (item.isRare) {
                    // Rare: faceted diamond
                    PointF topPoly[4] = {
                        PointF(cx + 18.0f, cy + 16.0f), PointF(cx + 36.0f, cy + 16.0f),
                        PointF(cx + 41.0f, cy + 24.0f), PointF(cx + 13.0f, cy + 24.0f)
                    };
                    PointF botPoly[3] = {
                        PointF(cx + 13.0f, cy + 24.0f), PointF(cx + 41.0f, cy + 24.0f),
                        PointF(cx + 27.0f, cy + 41.0f)
                    };
                    SolidBrush dTop(Color(255, 238, 242, 255));
                    SolidBrush dBot(Color(255, 165, 180, 252));
                    g.FillPolygon(&dTop, topPoly, 4);
                    g.FillPolygon(&dBot, botPoly, 3);
                } else {
                    // Standard 2026: stylized trophy cup
                    SolidBrush cupBr(Color(255, 250, 252, 255));
                    g.FillRectangle(&cupBr, cx + 19.0f, cy + 14.0f, 16.0f, 13.0f);
                    g.FillRectangle(&cupBr, cx + 25.0f, cy + 27.0f, 4.0f, 7.0f);
                    g.FillRectangle(&cupBr, cx + 20.0f, cy + 34.0f, 14.0f, 3.0f);
                    Pen hPen(Color(255, 250, 252, 255), 2.0f);
                    g.DrawArc(&hPen, cx + 14.0f, cy + 16.0f, 6.0f, 8.0f, 90.0f, 180.0f);
                    g.DrawArc(&hPen, cx + 34.0f, cy + 16.0f, 6.0f, 8.0f, 270.0f, 180.0f);
                }
            }

            if (expand > 0.55f) {
                float textFade = std::min(1.0f, (expand - 0.55f) / 0.45f);
                BYTE ta = static_cast<BYTE>(textFade * 255.0f);
                SolidBrush whiteBr(Color(ta, 255, 255, 255));
                SolidBrush subBr(Color(ta, 212, 218, 228));
                float rightReserve = artBmp ? 74.0f : 22.0f;

                const wchar_t* hdr = item.isProgress
                    ? LText(L"Progresso da conquista", L"Achievement progress", L"Progreso del logro")
                    : (item.isMythic
                        ? LText(L"Conquista M\u00EDtica desbloqueada!", L"Mythic achievement unlocked!", L"\u00A1Logro M\u00EDtico desbloqueado!")
                        : (item.isRare
                            ? LText(L"Conquista rara desbloqueada!", L"Rare achievement unlocked!", L"\u00A1Logro raro desbloqueado!")
                            : LText(L"Conquista desbloqueada!", L"Achievement unlocked!", L"\u00A1Logro desbloqueado!")));
                g.DrawString(hdr, -1, &fTitle, RectF(pillX + 76.0f, 19.0f, pillW - 76.0f - rightReserve, 22.0f), &sfLeft, &whiteBr);

                if (!item.isProgress && item.gamerscore > 0) {
                    // Authentic white circle "G" badge before score - title
                    SolidBrush gCircle(Color(ta, 255, 255, 255));
                    g.FillEllipse(&gCircle, pillX + 76.0f, 46.0f, 17.0f, 17.0f);
                    SolidBrush gDark(Color(ta, 22, 24, 28));
                    g.DrawString(L"G", -1, &fGIcon, RectF(pillX + 76.0f, 45.5f, 17.0f, 17.0f), &sfCenter, &gDark);
                    wchar_t lineBuf[256];
                    std::swprintf(lineBuf, 256, L"%d - %s", item.gamerscore, titleW.c_str());
                    g.DrawString(lineBuf, -1, &fSub, RectF(pillX + 98.0f, 46.0f, pillW - 98.0f - rightReserve, 20.0f), &sfLeft, &subBr);
                } else {
                    g.DrawString(titleW.c_str(), -1, &fSub, RectF(pillX + 76.0f, 44.0f, pillW - 76.0f - rightReserve, 18.0f), &sfLeft, &subBr);
                }

                if (item.isProgress) {
                    float barX = pillX + 76.0f;
                    float barW = pillW - 76.0f - rightReserve;
                    GraphicsPath barBgP;
                    AddRoundedRect(barBgP, barX, 66.0f, barW, 5.0f, 2.5f);
                    SolidBrush barBg(Color(static_cast<BYTE>(textFade * 60), 255, 255, 255));
                    g.FillPath(&barBg, &barBgP);
                    float fillW = std::max(5.0f, barW * progFrac);
                    GraphicsPath barFgP;
                    AddRoundedRect(barFgP, barX, 66.0f, fillW, 5.0f, 2.5f);
                    SolidBrush barFg(Color(ta, 34, 194, 34));
                    g.FillPath(&barFg, &barFgP);
                }

                if (artBmp && expand > 0.75f) {
                    float artX = pillX + pillW - 64.0f;
                    float artY = 23.0f;
                    DrawIconImage(g, artBmp, artX, artY, 48.0f, 48.0f, 24.0f, false, textFade);
                    Pen artRim(Color(static_cast<BYTE>(textFade * 170), accentCol.GetR(), accentCol.GetG(), accentCol.GetB()), 1.5f);
                    g.DrawEllipse(&artRim, artX, artY, 48.0f, 48.0f);
                }
            }
        } else if (style == PlatformStyle::PlayStation5) {
            // PlayStation 5 (2026): compact dark card top-right, real trophy art left, [mini trophy + title] top, "Trophy earned!" + counter bottom, PS badge right
            GraphicsPath card;
            AddRoundedRect(card, 6.0f, 10.0f, W - 12.0f, 76.0f, 12.0f);
            LinearGradientBrush bg(PointF(6, 10), PointF(W - 6.0f, 86), Color(246, 30, 33, 40), Color(250, 20, 22, 28));
            g.FillPath(&bg, &card);

            Color tierCol(255, 214, 154, 102);
            Color edgeCol(55, 255, 255, 255);
            if (item.tier == TrophyTier::Silver) { tierCol = Color(255, 214, 222, 234); edgeCol = Color(85, 214, 222, 234); }
            else if (item.tier == TrophyTier::Gold) { tierCol = Color(255, 248, 204, 88); edgeCol = Color(140, 248, 204, 88); }
            else if (item.tier == TrophyTier::Platinum) { tierCol = Color(255, 118, 196, 255); edgeCol = Color(175, 118, 196, 255); }

            Pen border(edgeCol, item.isRare ? 1.5f : 1.0f);
            g.DrawPath(&border, &card);

            // Real achievement artwork on left (52x52)
            if (artBmp) {
                DrawIconImage(g, artBmp, 18.0f, 22.0f, 52.0f, 52.0f, 7.0f, false, 1.0f);
                GraphicsPath artEdgeP;
                AddRoundedRect(artEdgeP, 18.0f, 22.0f, 52.0f, 52.0f, 7.0f);
                Pen artEdge(Color(115, tierCol.GetR(), tierCol.GetG(), tierCol.GetB()), 1.2f);
                g.DrawPath(&artEdge, &artEdgeP);
            } else {
                GraphicsPath iconBox;
                AddRoundedRect(iconBox, 18.0f, 22.0f, 52.0f, 52.0f, 8.0f);
                SolidBrush iconBg(Color(255, 36, 41, 54));
                g.FillPath(&iconBg, &iconBox);
                SolidBrush cupFill(tierCol);
                g.FillEllipse(&cupFill, 34.0f, 32.0f, 20.0f, 18.0f);
                Pen cupStem(tierCol, 2.5f);
                g.DrawLine(&cupStem, 44.0f, 50.0f, 44.0f, 59.0f);
                g.DrawLine(&cupStem, 36.0f, 60.0f, 52.0f, 60.0f);
            }

            // Mini trophy icon inline before title (authentic PS5 layout)
            SolidBrush miniCup(tierCol);
            g.FillEllipse(&miniCup, 82.0f, 24.0f, 11.0f, 10.0f);
            Pen miniStem(tierCol, 1.8f);
            g.DrawLine(&miniStem, 87.5f, 34.0f, 87.5f, 39.0f);
            g.DrawLine(&miniStem, 83.5f, 39.5f, 91.5f, 39.5f);

            SolidBrush whiteBr(Color(255, 250, 252, 255));
            SolidBrush subBr(item.isRare ? tierCol : Color(255, 168, 178, 194));
            g.DrawString(titleW.c_str(), -1, &fTitle, RectF(98.0f, 22.0f, W - 166.0f, 22.0f), &sfLeft, &whiteBr);

            const wchar_t* psSub = item.isProgress
                ? LText(L"Progresso do trof\u00E9u", L"Trophy progress", L"Progreso del trofeo")
                : (item.tier == TrophyTier::Platinum
                    ? LText(L"Trof\u00E9u de Platina conquistado!", L"Platinum Trophy earned!", L"\u00A1Trofeo de Platino obtenido!")
                    : (item.tier == TrophyTier::Gold
                        ? LText(L"Trof\u00E9u de Ouro conquistado!", L"Gold Trophy earned!", L"\u00A1Trofeo de Oro obtenido!")
                        : LText(L"Trof\u00E9u conquistado!", L"Trophy earned!", L"\u00A1Trofeo obtenido!")));

            if (item.isProgress) {
                g.DrawString(psSub, -1, &fSub, RectF(82.0f, 45.0f, W - 150.0f, 16.0f), &sfLeft, &subBr);
                float barX = 82.0f;
                float barW = W - 152.0f;
                GraphicsPath barBgP;
                AddRoundedRect(barBgP, barX, 65.0f, barW, 5.5f, 2.75f);
                SolidBrush barBg(Color(55, 255, 255, 255));
                g.FillPath(&barBg, &barBgP);
                float fillW = std::max(6.0f, barW * progFrac);
                GraphicsPath barFgP;
                AddRoundedRect(barFgP, barX, 65.0f, fillW, 5.5f, 2.75f);
                LinearGradientBrush barFg(PointF(barX, 65.0f), PointF(barX + fillW, 65.0f),
                    Color(255, 0, 112, 209), Color(255, 77, 163, 255));
                g.FillPath(&barFg, &barFgP);
            } else {
                g.DrawString(psSub, -1, &fSub, RectF(82.0f, 48.0f, W - 150.0f, 18.0f), &sfLeft, &subBr);
            }

            // Right badge pill: counter or %
            GraphicsPath cntBox;
            AddRoundedRect(cntBox, W - 64.0f, 35.0f, 46.0f, 24.0f, 12.0f);
            SolidBrush cntBg(item.isProgress ? Color(70, 59, 130, 246) : Color(32, 255, 255, 255));
            g.FillPath(&cntBg, &cntBox);
            SolidBrush cntFg(item.isProgress ? Color(255, 147, 197, 253) : Color(255, 232, 238, 248));
            g.DrawString(counterBuf, -1, &fBadge, RectF(W - 64.0f, 35.0f, 46.0f, 24.0f), &sfCenter, &cntFg);
        } else if (style == PlatformStyle::Mare) {
            // GTAVI Mare: tilted polaroid left, Georgia italic title, sunset disc + palm right, tide bar bottom
            Color hotCol = item.isMythic ? Color(255, 166, 238, 255) : (item.isRare ? Color(255, 255, 212, 138) : Color(255, 255, 169, 151));
            Color coldCol = item.isMythic ? Color(255, 188, 172, 255) : (item.isRare ? Color(255, 255, 144, 108) : Color(255, 253, 128, 180));
            Color blueCol = item.isMythic ? Color(255, 91, 182, 218) : (item.isRare ? Color(255, 240, 100, 171) : Color(255, 152, 139, 250));

            GraphicsPath card;
            REAL rr = 11.0f;
            REAL tr = 48.0f;
            card.AddArc(4.0f, 4.0f, rr * 2, rr * 2, 180.0f, 90.0f);
            card.AddArc(W - 4.0f - tr * 2, 4.0f, tr * 2, tr * 2, 270.0f, 90.0f);
            card.AddArc(W - 4.0f - rr * 2, H - 4.0f - rr * 2, rr * 2, rr * 2, 0.0f, 90.0f);
            card.AddArc(4.0f, H - 4.0f - rr * 2, rr * 2, rr * 2, 90.0f, 90.0f);
            card.CloseFigure();

            LinearGradientBrush bg(PointF(4.0f, 4.0f), PointF(static_cast<REAL>(W - 4), static_cast<REAL>(H - 4)),
                Color(247, 22, 19, 43), Color(240, 73, 35, 67));
            g.FillPath(&bg, &card);

            Region clipRgn(&card);
            GraphicsState st = g.Save();
            g.SetClip(&clipRgn);

            // Sunset disc on right
            REAL sunX = static_cast<REAL>(W - 102);
            REAL sunY = 18.0f + (1.0f - eIn) * 40.0f;
            LinearGradientBrush sunBr(PointF(sunX, sunY), PointF(sunX, sunY + 86.0f),
                item.isMythic ? Color(235, 166, 238, 255) : Color(235, 255, 203, 136),
                item.isMythic ? Color(235, 91, 182, 218) : Color(235, 216, 95, 155));
            g.FillEllipse(&sunBr, sunX, sunY, 86.0f, 86.0f);
            SolidBrush cutBr(Color(240, 56, 27, 54));
            for (int sl = 0; sl < 5; ++sl) {
                g.FillRectangle(&cutBr, sunX - 2.0f, sunY + 46.0f + sl * 8.5f, 90.0f, 1.5f + sl * 0.6f);
            }
            // Stylized palm silhouette
            Pen palmTrunk(Color(240, 36, 22, 48), 3.2f);
            g.DrawBezier(&palmTrunk, sunX + 54.0f, sunY + 88.0f, sunX + 52.0f, sunY + 62.0f, sunX + 58.0f, sunY + 42.0f, sunX + 66.0f, sunY + 26.0f);
            Pen palmLeaf(Color(240, 36, 22, 48), 2.2f);
            g.DrawArc(&palmLeaf, sunX + 38.0f, sunY + 18.0f, 28.0f, 18.0f, 185.0f, 120.0f);
            g.DrawArc(&palmLeaf, sunX + 62.0f, sunY + 18.0f, 26.0f, 18.0f, 235.0f, 120.0f);
            g.DrawArc(&palmLeaf, sunX + 44.0f, sunY + 26.0f, 24.0f, 18.0f, 165.0f, 110.0f);
            g.DrawArc(&palmLeaf, sunX + 60.0f, sunY + 26.0f, 24.0f, 18.0f, 255.0f, 110.0f);

            // Bottom tide bar
            REAL tideW = (W - 8.0f) * (item.isProgress ? progFrac : eIn);
            LinearGradientBrush tideBr(PointF(4.0f, 0.0f), PointF(static_cast<REAL>(W - 4), 0.0f), blueCol, hotCol);
            g.FillRectangle(&tideBr, 4.0f, static_cast<REAL>(H - 8), std::max(8.0f, tideW), 4.0f);
            g.Restore(st);

            Pen topEdge(Color(48, 255, 222, 233), 1.0f);
            g.DrawPath(&topEdge, &card);

            // Tilted polaroid photo on left
            GraphicsState pSt = g.Save();
            g.TranslateTransform(58.0f, 60.0f);
            g.RotateTransform(-5.0f - (1.0f - eIn) * 10.0f);
            SolidBrush polShadow(Color(145, 16, 7, 32));
            g.FillRectangle(&polShadow, -41.0f, -43.0f, 84.0f, 90.0f);
            SolidBrush polFrame(Color(255, 255, 241, 219));
            g.FillRectangle(&polFrame, -42.0f, -45.0f, 84.0f, 90.0f);
            if (artBmp) {
                DrawIconImage(g, artBmp, -38.0f, -41.0f, 76.0f, 76.0f, 0.0f, false, 1.0f);
            } else {
                LinearGradientBrush phBg(PointF(-38, -41), PointF(38, 35), Color(255, 72, 32, 92), Color(255, 36, 18, 56));
                g.FillRectangle(&phBg, -38.0f, -41.0f, 76.0f, 76.0f);
                SolidBrush phStar(hotCol);
                g.FillEllipse(&phStar, -16.0f, -19.0f, 32.0f, 32.0f);
            }
            g.Restore(pSt);

            FontFamily georgiaFam(L"Georgia");
            Font fMareTitle(&georgiaFam, 24.0f, FontStyleBoldItalic, UnitPixel);
            Font fMareKick(&fontFam, 10.5f, FontStyleBold, UnitPixel);
            Font fMareDesc(&fontFam, 13.0f, FontStyleRegular, UnitPixel);

            SolidBrush hotBr(hotCol);
            SolidBrush textBr(Color(255, 255, 240, 223));
            SolidBrush descBr(Color(255, 229, 207, 219));

            const wchar_t* hdr = item.isProgress
                ? LText(L"PROGRESSO", L"PROGRESS", L"PROGRESO")
                : (item.isMythic
                    ? LText(L"CONQUISTA M\u00CDTICA", L"MYTHIC ACHIEVEMENT", L"LOGRO M\u00CDTICO")
                    : (item.isRare
                        ? LText(L"CONQUISTA RARA", L"RARE ACHIEVEMENT", L"LOGRO RARO")
                        : LText(L"CONQUISTA DESBLOQUEADA", L"ACHIEVEMENT UNLOCKED", L"LOGRO DESBLOQUEADO")));
            g.DrawString(hdr, -1, &fMareKick, RectF(116.0f, 22.0f, W - 210.0f, 16.0f), &sfLeft, &hotBr);
            g.DrawString(titleW.c_str(), -1, &fMareTitle, RectF(116.0f, 40.0f, W - 210.0f, 32.0f), &sfLeft, &textBr);
            g.DrawString(item.isProgress ? counterBuf : subW.c_str(), -1, &fMareDesc, RectF(116.0f, 76.0f, W - 210.0f, 20.0f), &sfLeft, &descBr);
        } else if (style == PlatformStyle::Mirage) {
            // GTAVI Mirage: Art-Deco stepped frame, golden sunburst fan rays, centered portrait & uppercase Georgia title
            Color hotCol = item.isMythic ? Color(255, 166, 238, 255) : (item.isRare ? Color(255, 255, 212, 138) : Color(255, 255, 215, 151));
            Color edgeCol = item.isMythic ? Color(255, 166, 238, 255) : Color(255, 232, 185, 130);

            // Sunburst fan rays behind upper notch
            float fanSpread = eIn;
            Pen fanPen(Color(static_cast<BYTE>(145 * fanSpread), edgeCol.GetR(), edgeCol.GetG(), edgeCol.GetB()), item.isRare ? 2.2f : 1.3f);
            for (int r = 1; r <= 11; ++r) {
                double ang = (r * 3.14159265) / 12.0;
                float rx = 268.0f + static_cast<float>(std::cos(ang)) * 108.0f * fanSpread;
                float ry = 62.0f - static_cast<float>(std::sin(ang)) * 56.0f * fanSpread;
                g.DrawLine(&fanPen, 268.0f, 68.0f, rx, ry);
            }

            PointF fullPoly[24] = {
                PointF(5, 81), PointF(17, 81), PointF(17, 68), PointF(33, 68),
                PointF(33, 55), PointF(197, 55), PointF(213, 39), PointF(323, 39),
                PointF(339, 55), PointF(503, 55), PointF(503, 68), PointF(519, 68),
                PointF(519, 81), PointF(531, 81), PointF(531, 144), PointF(519, 144),
                PointF(519, 156), PointF(503, 156), PointF(503, 166), PointF(33, 166),
                PointF(33, 156), PointF(17, 156), PointF(17, 144), PointF(5, 144)
            };
            GraphicsPath decoPath;
            decoPath.AddPolygon(fullPoly, 24);
            SolidBrush decoFill(Color(246, 32, 23, 42));
            g.FillPath(&decoFill, &decoPath);
            Pen decoPen(edgeCol, 1.5f);
            g.DrawPath(&decoPen, &decoPath);

            Pen innerPen(Color(165, edgeCol.GetR(), edgeCol.GetG(), edgeCol.GetB()), 1.0f);
            g.DrawLine(&innerPen, 53.0f, 83.0f, 140.0f, 83.0f);
            g.DrawLine(&innerPen, 69.0f, 88.0f, 140.0f, 88.0f);
            g.DrawLine(&innerPen, 396.0f, 83.0f, 483.0f, 83.0f);
            g.DrawLine(&innerPen, 396.0f, 88.0f, 467.0f, 88.0f);

            // Centered framed portrait
            SolidBrush portBg(Color(255, 41, 22, 51));
            g.FillRectangle(&portBg, 234.0f, 6.0f, 68.0f, 68.0f);
            Pen portOut(Color(210, 206, 143, 109), 1.0f);
            g.DrawRectangle(&portOut, 231.0f, 3.0f, 74.0f, 74.0f);
            Pen portIn(edgeCol, 1.2f);
            g.DrawRectangle(&portIn, 234.0f, 6.0f, 68.0f, 68.0f);
            if (artBmp) {
                DrawIconImage(g, artBmp, 238.0f, 10.0f, 60.0f, 60.0f, 0.0f, false, 1.0f);
            } else {
                SolidBrush pStar(hotCol);
                g.FillEllipse(&pStar, 252.0f, 24.0f, 32.0f, 32.0f);
            }

            FontFamily georgiaFam(L"Georgia");
            Font fMirTitle(&georgiaFam, 21.0f, FontStyleRegular, UnitPixel);
            Font fMirKick(&fontFam, 10.0f, FontStyleBold, UnitPixel);
            Font fMirDesc(&fontFam, 12.5f, FontStyleRegular, UnitPixel);
            StringFormat sfMid;
            sfMid.SetAlignment(StringAlignmentCenter);
            sfMid.SetTrimming(StringTrimmingEllipsisCharacter);
            sfMid.SetFormatFlags(StringFormatFlagsNoWrap);

            SolidBrush kickBr(hotCol);
            SolidBrush titleBr(Color(255, 255, 240, 216));
            SolidBrush descBr(Color(255, 230, 182, 190));

            const wchar_t* hdr = item.isProgress
                ? LText(L"PROGRESSO DO LOGRO", L"ACHIEVEMENT PROGRESS", L"PROGRESO DEL LOGRO")
                : (item.isMythic ? LText(L"M\u00CDTICA • 100%", L"MYTHIC • 100%", L"M\u00CDTICO • 100%")
                : (item.isRare ? LText(L"CONQUISTA RARA", L"RARE ACHIEVEMENT", L"LOGRO RARO")
                : LText(L"CONQUISTA DESBLOQUEADA", L"ACHIEVEMENT UNLOCKED", L"LOGRO DESBLOQUEADO")));
            g.DrawString(hdr, -1, &fMirKick, RectF(50.0f, 80.0f, W - 100.0f, 16.0f), &sfMid, &kickBr);
            g.DrawString(titleW.c_str(), -1, &fMirTitle, RectF(46.0f, 99.0f, W - 92.0f, 28.0f), &sfMid, &titleBr);
            g.DrawString(item.isProgress ? counterBuf : subW.c_str(), -1, &fMirDesc, RectF(46.0f, 131.0f, W - 92.0f, 20.0f), &sfMid, &descBr);
        } else if (style == PlatformStyle::Radio99) {
            // GTAVI Radio 99: chamfered dark navy card, left gradient signal block + EQ bars, VI FM kicker, right art, dial ticks
            Color hotCol = item.isMythic ? Color(255, 166, 238, 255) : (item.isRare ? Color(255, 255, 212, 138) : Color(255, 255, 169, 151));
            Color coldCol = item.isMythic ? Color(255, 188, 172, 255) : (item.isRare ? Color(255, 255, 144, 108) : Color(255, 253, 128, 180));
            Color blueCol = item.isMythic ? Color(255, 91, 182, 218) : (item.isRare ? Color(255, 240, 100, 171) : Color(255, 152, 139, 250));

            PointF radPoly[5] = {
                PointF(4, 4), PointF(static_cast<REAL>(W - 4), 4),
                PointF(static_cast<REAL>(W - 4), static_cast<REAL>(H - 22)),
                PointF(static_cast<REAL>(W - 22), static_cast<REAL>(H - 4)),
                PointF(4, static_cast<REAL>(H - 4))
            };
            GraphicsPath card;
            card.AddPolygon(radPoly, 5);
            LinearGradientBrush bg(PointF(4, 4), PointF(static_cast<REAL>(W - 4), static_cast<REAL>(H - 4)),
                Color(246, 26, 34, 69), Color(242, 13, 23, 40));
            g.FillPath(&bg, &card);

            Region clipRgn(&card);
            GraphicsState st = g.Save();
            g.SetClip(&clipRgn);

            // Left signal block
            LinearGradientBrush sigBr(PointF(4, 4), PointF(98, static_cast<REAL>(H - 4)), hotCol, blueCol);
            g.FillRectangle(&sigBr, 4.0f, 4.0f, 94.0f, static_cast<REAL>(H - 8));

            Font fBrand(&fontFam, 22.0f, FontStyleBoldItalic, UnitPixel);
            SolidBrush sigDark(Color(255, 20, 23, 49));
            g.DrawString(L"VI", -1, &fBrand, RectF(4.0f, 22.0f, 94.0f, 28.0f), &sfCenter, &sigDark);

            // Equalizer bars
            const int eqH[11] = { 4, 12, 19, 11, 7, 15, 9, 5, 16, 10, 4 };
            for (int b = 0; b < 11; ++b) {
                float mod = 0.65f + 0.45f * std::sin(enterT * 9.0f + b * 1.4f);
                float bh = std::max(3.0f, static_cast<float>(eqH[b]) * mod);
                g.FillRectangle(&sigDark, 24.0f + b * 5.0f, 70.0f - bh * 0.5f, 3.0f, bh);
            }
            g.Restore(st);

            // Right achievement art
            if (artBmp) {
                DrawIconImage(g, artBmp, static_cast<REAL>(W - 92), 18.0f, 76.0f, 76.0f, 4.0f, false, 1.0f);
            } else {
                SolidBrush rArtBg(Color(255, 36, 44, 82));
                g.FillRectangle(&rArtBg, static_cast<REAL>(W - 92), 18.0f, 76.0f, 76.0f);
                SolidBrush rStar(hotCol);
                g.FillEllipse(&rStar, static_cast<REAL>(W - 68), 42.0f, 28.0f, 28.0f);
            }

            Font fRadTitle(&fontFam, 21.0f, FontStyleBoldItalic, UnitPixel);
            Font fRadKick(&fontFam, 11.0f, FontStyleBold, UnitPixel);
            Font fRadDesc(&fontFam, 13.0f, FontStyleRegular, UnitPixel);
            SolidBrush kickBr(Color(255, 177, 218, 250));
            SolidBrush whiteBr(Color(255, 242, 246, 255));
            SolidBrush descBr(Color(255, 198, 199, 218));

            const wchar_t* hdr = item.isProgress
                ? LText(L"VI FM / PROGRESSO", L"VI FM / PROGRESS", L"VI FM / PROGRESO")
                : (item.isMythic ? LText(L"VI FM / M\u00CDTICA", L"VI FM / MYTHIC", L"VI FM / M\u00CDTICO")
                : (item.isRare ? LText(L"VI FM / RARA", L"VI FM / RARE", L"VI FM / RARA")
                : LText(L"VI FM / DESBLOQUEADA", L"VI FM / UNLOCKED", L"VI FM / DESBLOQUEADO")));
            g.DrawString(hdr, -1, &fRadKick, RectF(112.0f, 16.0f, W - 216.0f, 16.0f), &sfLeft, &kickBr);
            g.DrawString(titleW.c_str(), -1, &fRadTitle, RectF(112.0f, 34.0f, W - 216.0f, 28.0f), &sfLeft, &whiteBr);
            g.DrawString(item.isProgress ? counterBuf : subW.c_str(), -1, &fRadDesc, RectF(112.0f, 66.0f, W - 216.0f, 18.0f), &sfLeft, &descBr);

            // Dial ticks & tuning needle
            Pen tickPen(Color(120, 160, 169, 195), 1.0f);
            for (int tx = 112; tx <= W - 108; tx += 7) {
                g.DrawLine(&tickPen, static_cast<REAL>(tx), static_cast<REAL>(H - 16), static_cast<REAL>(tx), static_cast<REAL>(H - 10));
            }
            float needleRatio = item.isProgress ? progFrac : (item.isMythic ? 0.96f : (item.isRare ? 0.86f : 0.72f));
            float nx = 112.0f + (W - 220.0f) * needleRatio * eIn;
            SolidBrush needleBr(coldCol);
            g.FillRectangle(&needleBr, nx, static_cast<REAL>(H - 20), 3.0f, 10.0f);
        } else {
            // Steam (2026): crisp dark card bottom-right, real 56x56 art with radiant golden showcase glow on rare achievements
            Color accent = item.isRare ? Color(255, 245, 197, 66) : Color(255, 102, 192, 244);
            GraphicsPath card;
            AddRoundedRect(card, 6.0f, 8.0f, W - 12.0f, 80.0f, 5.0f);
            LinearGradientBrush bg(PointF(6, 8), PointF(W - 6.0f, 88),
                item.isRare ? Color(250, 40, 35, 24) : Color(250, 32, 46, 64),
                Color(252, 20, 27, 38));
            g.FillPath(&bg, &card);
            Pen border(item.isRare ? Color(175, 245, 197, 66) : Color(95, 102, 192, 244), item.isRare ? 1.5f : 1.0f);
            g.DrawPath(&border, &card);

            // Radiant golden glow behind rare icon (Steam 2026 showcase style)
            if (item.isRare) {
                for (int gl = 4; gl >= 1; --gl) {
                    float pad = static_cast<float>(gl) * 2.5f;
                    BYTE ga = static_cast<BYTE>(18 + (5 - gl) * 20);
                    Pen glowPen(Color(ga, 245, 197, 66), 2.5f);
                    g.DrawRectangle(&glowPen, 18.0f - pad, 20.0f - pad, 56.0f + pad * 2.0f, 56.0f + pad * 2.0f);
                }
            }

            if (artBmp) {
                DrawIconImage(g, artBmp, 18.0f, 20.0f, 56.0f, 56.0f, 2.0f, false, 1.0f);
            } else {
                SolidBrush iconBg(item.isRare ? Color(255, 68, 56, 28) : Color(255, 42, 71, 94));
                g.FillRectangle(&iconBg, 18.0f, 20.0f, 56.0f, 56.0f);
                if (item.isProgress) {
                    Pen trk(Color(65, 255, 255, 255), 3.2f);
                    g.DrawEllipse(&trk, 29.0f, 31.0f, 34.0f, 34.0f);
                    Pen arc(accent, 3.2f);
                    g.DrawArc(&arc, 29.0f, 31.0f, 34.0f, 34.0f, -90.0f, 360.0f * progFrac);
                } else {
                    Pen checkPen(Color(255, 255, 255, 255), 2.5f);
                    g.DrawLine(&checkPen, 36.0f, 48.0f, 43.0f, 55.0f);
                    g.DrawLine(&checkPen, 43.0f, 55.0f, 57.0f, 39.0f);
                }
            }
            Pen iconEdge(accent, item.isRare ? 2.0f : 1.2f);
            g.DrawRectangle(&iconEdge, 18.0f, 20.0f, 56.0f, 56.0f);

            SolidBrush accentBr(accent);
            SolidBrush whiteBr(Color(255, 255, 255, 255));
            SolidBrush subBr(Color(255, 143, 163, 184));
            const wchar_t* hdr = item.isProgress
                ? LText(L"PROGRESSO DA CONQUISTA", L"ACHIEVEMENT PROGRESS", L"PROGRESO DEL LOGRO")
                : (item.isRare
                    ? LText(L"CONQUISTA RARA DESBLOQUEADA", L"RARE ACHIEVEMENT UNLOCKED", L"LOGRO RARO DESBLOQUEADO")
                    : LText(L"CONQUISTA DESBLOQUEADA", L"ACHIEVEMENT UNLOCKED", L"LOGRO DESBLOQUEADO"));
            g.DrawString(hdr, -1, &fHeaderBold, RectF(86.0f, 17.0f, 260.0f, 18.0f), &sfLeft, &accentBr);
            g.DrawString(counterBuf, -1, &fBadge, RectF(W - 82.0f, 17.0f, 64.0f, 18.0f), &sfRight, item.isProgress || item.isRare ? &accentBr : &subBr);
            g.DrawString(titleW.c_str(), -1, &fTitle, RectF(86.0f, 37.0f, W - 104.0f, 22.0f), &sfLeft, &whiteBr);
            if (item.isProgress) {
                float barX = 86.0f;
                float barW = W - 108.0f;
                SolidBrush barBg(Color(55, 255, 255, 255));
                g.FillRectangle(&barBg, barX, 65.0f, barW, 6.0f);
                SolidBrush barFg(accent);
                g.FillRectangle(&barFg, barX, 65.0f, std::max(4.0f, barW * progFrac), 6.0f);
            } else {
                g.DrawString(subW.c_str(), -1, &fSub, RectF(86.0f, 60.0f, W - 104.0f, 18.0f), &sfLeft, &subBr);
            }
        }
    }

    RECT grc = GetGameRect();
    int gw = grc.right - grc.left;
    int gh = grc.bottom - grc.top;
    int x = grc.left + (gw - W) / 2;
    int y = grc.bottom - H - 56;
    if (style == PlatformStyle::XboxSeries) {
        y += static_cast<int>((1.0f - eIn) * 26.0f + eOut * 22.0f);
    } else if (style == PlatformStyle::PlayStation5) {
        x = grc.right - W - 28 + static_cast<int>((1.0f - eIn) * 64.0f + eOut * 56.0f);
        y = grc.top + 28;
    } else if (style == PlatformStyle::Mare) {
        x = grc.left + (gw - W) / 2;
        y = grc.top + 26 - static_cast<int>((1.0f - eIn) * 44.0f + eOut * 28.0f);
    } else if (style == PlatformStyle::Mirage) {
        x = grc.left + (gw - W) / 2;
        y = grc.top + 22 + static_cast<int>((1.0f - eIn) * 30.0f + eOut * 24.0f);
    } else if (style == PlatformStyle::Radio99) {
        x = grc.left + 28 - static_cast<int>((1.0f - eIn) * 90.0f + eOut * 70.0f);
        y = grc.bottom - H - 28;
    } else if (style == PlatformStyle::Steam) {
        x = grc.right - W - 24;
        y = grc.bottom - H - 28 + static_cast<int>((1.0f - eIn) * 52.0f + eOut * 48.0f);
    }

    POINT ptDst{ x, y };
    SIZE sz{ W, H };
    POINT ptSrc{ 0, 0 };
    BLENDFUNCTION bf{};
    bf.BlendOp = AC_SRC_OVER;
    bf.SourceConstantAlpha = static_cast<BYTE>(std::max(0.0f, std::min(1.0f, alpha)) * 255.0f);
    bf.AlphaFormat = AC_SRC_ALPHA;

    UpdateLayeredWindow(hwnd, screenDc, &ptDst, &sz, memDc, &ptSrc, 0, &bf, ULW_ALPHA);

    SelectObject(memDc, oldBmp);
    DeleteObject(bmp);
    DeleteDC(memDc);
    ReleaseDC(nullptr, screenDc);
}

struct HitRect {
    int id;
    int x, y, w, h;
};

enum UiActionId : int {
    UI_STYLE_XBOX = 1,
    UI_STYLE_PS5 = 2,
    UI_STYLE_STEAM = 3,
    UI_CYCLE_LANG = 4,
    UI_TOGGLE_SOUND = 5,
    UI_BTN_TEST = 6,
    UI_BTN_CLOSE = 7,
    UI_TOGGLE_PROGRESS = 8,
    UI_TOGGLE_NOTIFY_LOAD = 9,
    UI_TAB_SETTINGS = 10,
    UI_TAB_ACHIEVEMENTS = 11,
    UI_FILTER_ALL = 12,
    UI_FILTER_UNLOCKED = 13,
    UI_FILTER_PROGRESS = 14,
    UI_FILTER_LOCKED = 15,
    UI_STYLE_MARE = 16,
    UI_REBIND_KEY = 17,
    UI_STYLE_MIRAGE = 18,
    UI_STYLE_RADIO = 19
};

enum class ConfigTab : int {
    Settings = 0,
    Achievements = 1
};

enum class AchFilter : int {
    All = 0,
    Unlocked = 1,
    InProgress = 2,
    Locked = 3
};

struct AchViewRow {
    int id;
    const AchievementMeta* meta;
    bool unlocked;
    uint32_t percent;
    std::string timestamp;
};

static std::vector<HitRect> g_uiRects;
static int g_hoverId = 0;
static ConfigTab g_activeTab = ConfigTab::Settings;
static AchFilter g_achFilter = AchFilter::All;
static int g_achScrollY = 0;
static int g_achMaxScroll = 0;
static bool g_waitingForKey = false;
static DWORD g_hotkeyCooldownTick = 0;

static std::wstring FormatShortTimestamp(const std::string& iso) {
    if (iso.size() >= 16 && iso[4] == '-' && iso[7] == '-' && (iso[10] == 'T' || iso[10] == ' ')) {
        std::string dd = iso.substr(8, 2);
        std::string mm = iso.substr(5, 2);
        std::string yyyy = iso.substr(0, 4);
        std::string hhmm = iso.substr(11, 5);
        return Utf8ToWide(dd + "/" + mm + "/" + yyyy + " " + hhmm);
    }
    return Utf8ToWide(iso);
}

static void ResizeConfigWindowForTab(HWND hwnd) {
    if (!hwnd) return;
    int cw = (g_activeTab == ConfigTab::Achievements) ? 640 : 440;
    int ch = (g_activeTab == ConfigTab::Achievements) ? 544 : 562;
    RECT grc = GetGameRect();
    int gw = grc.right - grc.left;
    int gh = grc.bottom - grc.top;
    int cx = grc.left + (gw - cw) / 2;
    int cy = grc.top + (gh - ch) / 2;
    SetWindowPos(hwnd, HWND_TOP, cx, cy, cw, ch, SWP_NOACTIVATE);
}

static void DrawConfigOverlay(HWND hwnd) {
    using namespace Gdiplus;
    RECT rc{};
    GetClientRect(hwnd, &rc);
    const int W = rc.right - rc.left;
    const int H = rc.bottom - rc.top;
    if (W <= 0 || H <= 0) return;

    HDC screenDc = GetDC(nullptr);
    HDC memDc = CreateCompatibleDC(screenDc);
    BITMAPINFO bmi{};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = W;
    bmi.bmiHeader.biHeight = -H;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    void* bits = nullptr;
    HBITMAP bmp = CreateDIBSection(memDc, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
    HGDIOBJ oldBmp = SelectObject(memDc, bmp);

    g_uiRects.clear();
    auto addRect = [&](int id, int x, int y, int w, int h) {
        g_uiRects.push_back({ id, x, y, w, h });
    };

    {
        Graphics g(memDc);
        g.SetSmoothingMode(SmoothingModeAntiAlias);
        g.SetTextRenderingHint(TextRenderingHintAntiAliasGridFit);
        g.Clear(Color(0, 0, 0, 0));

        GraphicsPath panel;
        AddRoundedRect(panel, 2.0f, 2.0f, W - 4.0f, H - 4.0f, 12.0f);
        LinearGradientBrush bg(PointF(0, 0), PointF(static_cast<REAL>(W), static_cast<REAL>(H)),
            Color(244, 22, 18, 30), Color(248, 38, 22, 48));
        g.FillPath(&bg, &panel);
        Pen border(Color(115, 255, 92, 168), 1.3f);
        g.DrawPath(&border, &panel);

        LinearGradientBrush topBar(PointF(18, 0), PointF(W - 18.0f, 0),
            Color(255, 255, 92, 168), Color(255, 168, 85, 247));
        g.FillRectangle(&topBar, 18.0f, 2.0f, W - 36.0f, 3.0f);

        FontFamily ff(L"Segoe UI");
        Font fLogo(&ff, 18.0f, FontStyleBold, UnitPixel);
        Font fSection(&ff, 11.0f, FontStyleBold, UnitPixel);
        Font fRow(&ff, 13.5f, FontStyleRegular, UnitPixel);
        Font fRowBold(&ff, 13.0f, FontStyleBold, UnitPixel);
        Font fBtn(&ff, 12.5f, FontStyleBold, UnitPixel);
        Font fHint(&ff, 11.0f, FontStyleRegular, UnitPixel);

        SolidBrush whiteBr(Color(255, 248, 246, 252));
        SolidBrush pinkBr(Color(255, 255, 108, 178));
        SolidBrush mutedBr(Color(255, 172, 164, 188));
        SolidBrush darkTxt(Color(255, 20, 16, 28));

        StringFormat sfLeft;
        sfLeft.SetLineAlignment(StringAlignmentCenter);
        sfLeft.SetFormatFlags(StringFormatFlagsNoWrap);
        StringFormat sfCenter;
        sfCenter.SetAlignment(StringAlignmentCenter);
        sfCenter.SetLineAlignment(StringAlignmentCenter);
        sfCenter.SetFormatFlags(StringFormatFlagsNoWrap);
        StringFormat sfRight;
        sfRight.SetAlignment(StringAlignmentFar);
        sfRight.SetLineAlignment(StringAlignmentCenter);
        sfRight.SetFormatFlags(StringFormatFlagsNoWrap);

        g.DrawString(LText(L"CONQUISTAS", L"ACHIEVEMENTS", L"LOGROS"), -1, &fLogo, RectF(22.0f, 14.0f, 260.0f, 24.0f), &sfLeft, &whiteBr);
        g.DrawString(L"GTAVI ACHIEVEMENT NOTIFIER", -1, &fSection, RectF(22.0f, 38.0f, 300.0f, 14.0f), &sfLeft, &pinkBr);

        addRect(UI_BTN_CLOSE, W - 44, 16, 28, 28);
        GraphicsPath closeP;
        AddRoundedRect(closeP, static_cast<REAL>(W - 44), 16.0f, 28.0f, 28.0f, 6.0f);
        SolidBrush closeBg(g_hoverId == UI_BTN_CLOSE ? Color(90, 255, 92, 168) : Color(30, 255, 255, 255));
        g.FillPath(&closeBg, &closeP);
        g.DrawString(L"\u00D7", -1, &fLogo, RectF(static_cast<REAL>(W - 44), 15.0f, 28.0f, 28.0f), &sfCenter, &whiteBr);

        // Snapshot unlock & progress state
        int unlockedCount = 0;
        int inProgressCount = 0;
        int totalGs = 0;
        int earnedGs = 0;
        std::vector<AchViewRow> allRows;
        allRows.reserve(55);
        EnterCriticalSection(&g_lock);
        for (int id = 1; id <= 55; ++id) {
            if (!kCatalog[id].name) continue;
            totalGs += kCatalog[id].gamerscore;
            std::string idStr = std::to_string(id);
            AchViewRow row{ id, &kCatalog[id], false, 0u, "" };
            for (const auto& u : g_unlocks) {
                if (u.id == idStr || u.name == kCatalog[id].name) {
                    row.unlocked = true;
                    row.percent = 100u;
                    row.timestamp = u.timestamp;
                    break;
                }
            }
            if (!row.unlocked) {
                for (const auto& p : g_progress) {
                    if (p.id == idStr) {
                        row.percent = p.percent;
                        row.timestamp = p.updatedAt;
                        break;
                    }
                }
            }
            if (row.unlocked) {
                ++unlockedCount;
                earnedGs += kCatalog[id].gamerscore;
            } else if (row.percent > 0u) {
                ++inProgressCount;
            }
            allRows.push_back(row);
        }
        LeaveCriticalSection(&g_lock);

        // Main navigation tabs (Settings | Achievements)
        int navY = 58;
        int navW = (W - 44 - 8) / 2;
        addRect(UI_TAB_SETTINGS, 22, navY, navW, 32);
        addRect(UI_TAB_ACHIEVEMENTS, 22 + navW + 8, navY, navW, 32);

        wchar_t achTabLabel[64];
        std::swprintf(achTabLabel, 64,
            LText(L"CONQUISTAS (%d/55)", L"ACHIEVEMENTS (%d/55)", L"LOGROS (%d/55)"), unlockedCount);
        const wchar_t* navLabels[2] = {
            LText(L"CONFIGURA\u00C7\u00D5ES", L"SETTINGS", L"AJUSTES"),
            achTabLabel
        };
        const int navIds[2] = { UI_TAB_SETTINGS, UI_TAB_ACHIEVEMENTS };
        for (int i = 0; i < 2; ++i) {
            int nx = 22 + i * (navW + 8);
            bool active = (static_cast<int>(g_activeTab) == i);
            bool hovered = (g_hoverId == navIds[i]);
            GraphicsPath np;
            AddRoundedRect(np, static_cast<REAL>(nx), static_cast<REAL>(navY), static_cast<REAL>(navW), 32.0f, 7.0f);
            if (active) {
                LinearGradientBrush navBr(PointF(static_cast<REAL>(nx), static_cast<REAL>(navY)),
                    PointF(static_cast<REAL>(nx + navW), static_cast<REAL>(navY)),
                    Color(255, 236, 72, 153), Color(255, 147, 51, 234));
                g.FillPath(&navBr, &np);
                g.DrawString(navLabels[i], -1, &fBtn, RectF(static_cast<REAL>(nx), static_cast<REAL>(navY), static_cast<REAL>(navW), 32.0f), &sfCenter, &whiteBr);
            } else {
                SolidBrush navIdle(hovered ? Color(55, 255, 92, 168) : Color(22, 255, 255, 255));
                g.FillPath(&navIdle, &np);
                Pen navPen(hovered ? Color(140, 255, 92, 168) : Color(36, 255, 255, 255), 1.0f);
                g.DrawPath(&navPen, &np);
                g.DrawString(navLabels[i], -1, &fBtn, RectF(static_cast<REAL>(nx), static_cast<REAL>(navY), static_cast<REAL>(navW), 32.0f), &sfCenter, &mutedBr);
            }
        }

        Pen divPen(Color(45, 255, 255, 255), 1.0f);
        g.DrawLine(&divPen, 22.0f, 100.0f, W - 22.0f, 100.0f);

        if (g_activeTab == ConfigTab::Settings) {
            g.DrawString(LText(L"ESTILO DA NOTIFICA\u00C7\u00C3O", L"NOTIFICATION STYLE", L"ESTILO DE NOTIFICACI\u00D3N"),
                -1, &fSection, RectF(22.0f, 110.0f, W - 44.0f, 18.0f), &sfLeft, &mutedBr);

            const wchar_t* tabLabels[6] = { L"MAR\u00C9", L"MIRAGE", L"RADIO 99", L"XBOX SERIES", L"PS5", L"STEAM" };
            const int tabIds[6] = { UI_STYLE_MARE, UI_STYLE_MIRAGE, UI_STYLE_RADIO, UI_STYLE_XBOX, UI_STYLE_PS5, UI_STYLE_STEAM };
            const PlatformStyle tabStyles[6] = {
                PlatformStyle::Mare, PlatformStyle::Mirage, PlatformStyle::Radio99,
                PlatformStyle::XboxSeries, PlatformStyle::PlayStation5, PlatformStyle::Steam
            };
            int tabW = (W - 44 - 12) / 3;
            for (int i = 0; i < 6; ++i) {
                int col = i % 3;
                int row = i / 3;
                int tx = 22 + col * (tabW + 6);
                int ty = 134 + row * 40;
                int th = 34;
                addRect(tabIds[i], tx, ty, tabW, th);
                bool active = (g_cfg.style == tabStyles[i]);
                bool hovered = (g_hoverId == tabIds[i]);

                GraphicsPath tp;
                AddRoundedRect(tp, static_cast<REAL>(tx), static_cast<REAL>(ty), static_cast<REAL>(tabW), static_cast<REAL>(th), 6.0f);
                if (active) {
                    LinearGradientBrush selBr(PointF(static_cast<REAL>(tx), static_cast<REAL>(ty)),
                        PointF(static_cast<REAL>(tx + tabW), static_cast<REAL>(ty)),
                        Color(255, 250, 248, 255), Color(255, 212, 202, 226));
                    g.FillPath(&selBr, &tp);
                    g.DrawString(tabLabels[i], -1, &fBtn, RectF(static_cast<REAL>(tx), static_cast<REAL>(ty), static_cast<REAL>(tabW), static_cast<REAL>(th)), &sfCenter, &darkTxt);
                } else {
                    SolidBrush idleBr(hovered ? Color(55, 255, 92, 168) : Color(26, 255, 255, 255));
                    g.FillPath(&idleBr, &tp);
                    Pen tpPen(hovered ? Color(140, 255, 92, 168) : Color(40, 255, 255, 255), 1.0f);
                    g.DrawPath(&tpPen, &tp);
                    g.DrawString(tabLabels[i], -1, &fBtn, RectF(static_cast<REAL>(tx), static_cast<REAL>(ty), static_cast<REAL>(tabW), static_cast<REAL>(th)), &sfCenter, &whiteBr);
                }
            }

            // Row 1: Language cycle
            int r1y = 224;
            addRect(UI_CYCLE_LANG, 22, r1y, W - 44, 38);
            GraphicsPath r1p;
            AddRoundedRect(r1p, 22.0f, static_cast<REAL>(r1y), W - 44.0f, 38.0f, 6.0f);
            SolidBrush r1bg(g_hoverId == UI_CYCLE_LANG ? Color(48, 255, 255, 255) : Color(20, 255, 255, 255));
            g.FillPath(&r1bg, &r1p);
            g.DrawString(LText(L"Idioma", L"Language", L"Idioma"), -1, &fRow, RectF(34.0f, static_cast<REAL>(r1y), 140.0f, 38.0f), &sfLeft, &whiteBr);

            const wchar_t* langLabel = L"<  Auto  >";
            if (g_cfg.lang == LangMode::Auto) langLabel = LText(L"<  Auto (PT-BR)  >", L"<  Auto (EN)  >", L"<  Auto (ES)  >");
            else if (g_cfg.lang == LangMode::PtBr) langLabel = L"<  Portugu\u00EAs (BR)  >";
            else if (g_cfg.lang == LangMode::En) langLabel = L"<  English  >";
            else if (g_cfg.lang == LangMode::Es) langLabel = L"<  Espa\u00F1ol  >";
            g.DrawString(langLabel, -1, &fRowBold, RectF(W - 210.0f, static_cast<REAL>(r1y), 176.0f, 38.0f), &sfRight, &pinkBr);

            // Row 2: Sound switch
            int r2y = 270;
            addRect(UI_TOGGLE_SOUND, 22, r2y, W - 44, 38);
            GraphicsPath r2p;
            AddRoundedRect(r2p, 22.0f, static_cast<REAL>(r2y), W - 44.0f, 38.0f, 6.0f);
            SolidBrush r2bg(g_hoverId == UI_TOGGLE_SOUND ? Color(48, 255, 255, 255) : Color(20, 255, 255, 255));
            g.FillPath(&r2bg, &r2p);
            g.DrawString(LText(L"Som da plataforma", L"Platform Sound", L"Sonido de plataforma"),
                -1, &fRow, RectF(34.0f, static_cast<REAL>(r2y), 215.0f, 38.0f), &sfLeft, &whiteBr);

            const wchar_t* onOff = g_cfg.playSound
                ? LText(L"Sim", L"On", L"S\u00ED")
                : LText(L"N\u00E3o", L"Off", L"No");
            g.DrawString(onOff, -1, &fRow, RectF(W - 135.0f, static_cast<REAL>(r2y), 52.0f, 38.0f), &sfRight, &mutedBr);

            GraphicsPath swTrack;
            AddRoundedRect(swTrack, W - 74.0f, static_cast<REAL>(r2y + 9), 40.0f, 20.0f, 10.0f);
            SolidBrush swBr(g_cfg.playSound ? Color(255, 255, 92, 168) : Color(70, 255, 255, 255));
            g.FillPath(&swBr, &swTrack);
            SolidBrush knobBr(Color(255, 255, 255, 255));
            g.FillEllipse(&knobBr, g_cfg.playSound ? (W - 52.0f) : (W - 72.0f), static_cast<REAL>(r2y + 11), 16.0f, 16.0f);

            // Row 3: Real-time progress switch
            int r3y = 316;
            addRect(UI_TOGGLE_PROGRESS, 22, r3y, W - 44, 38);
            GraphicsPath r3p;
            AddRoundedRect(r3p, 22.0f, static_cast<REAL>(r3y), W - 44.0f, 38.0f, 6.0f);
            SolidBrush r3bg(g_hoverId == UI_TOGGLE_PROGRESS ? Color(48, 255, 255, 255) : Color(20, 255, 255, 255));
            g.FillPath(&r3bg, &r3p);
            g.DrawString(LText(L"Progresso em tempo real", L"Real-time progress", L"Progreso en tiempo real"),
                -1, &fRow, RectF(34.0f, static_cast<REAL>(r3y), 225.0f, 38.0f), &sfLeft, &whiteBr);

            const wchar_t* progOnOff = g_cfg.showProgress
                ? LText(L"Sim", L"On", L"S\u00ED")
                : LText(L"N\u00E3o", L"Off", L"No");
            g.DrawString(progOnOff, -1, &fRow, RectF(W - 135.0f, static_cast<REAL>(r3y), 52.0f, 38.0f), &sfRight, &mutedBr);

            GraphicsPath swTrackP;
            AddRoundedRect(swTrackP, W - 74.0f, static_cast<REAL>(r3y + 9), 40.0f, 20.0f, 10.0f);
            SolidBrush swBrP(g_cfg.showProgress ? Color(255, 255, 92, 168) : Color(70, 255, 255, 255));
            g.FillPath(&swBrP, &swTrackP);
            g.FillEllipse(&knobBr, g_cfg.showProgress ? (W - 52.0f) : (W - 72.0f), static_cast<REAL>(r3y + 11), 16.0f, 16.0f);

            // Row 4: Notify on save load switch
            int r4y = 362;
            addRect(UI_TOGGLE_NOTIFY_LOAD, 22, r4y, W - 44, 38);
            GraphicsPath r4p;
            AddRoundedRect(r4p, 22.0f, static_cast<REAL>(r4y), W - 44.0f, 38.0f, 6.0f);
            SolidBrush r4bg(g_hoverId == UI_TOGGLE_NOTIFY_LOAD ? Color(48, 255, 255, 255) : Color(20, 255, 255, 255));
            g.FillPath(&r4bg, &r4p);
            g.DrawString(LText(L"Notificar ao carregar save", L"Notify on save load", L"Notificar al cargar"),
                -1, &fRow, RectF(34.0f, static_cast<REAL>(r4y), 225.0f, 38.0f), &sfLeft, &whiteBr);

            const wchar_t* loadOnOff = g_cfg.notifyOnLoad
                ? LText(L"Sim", L"On", L"S\u00ED")
                : LText(L"N\u00E3o", L"Off", L"No");
            g.DrawString(loadOnOff, -1, &fRow, RectF(W - 135.0f, static_cast<REAL>(r4y), 52.0f, 38.0f), &sfRight, &mutedBr);

            GraphicsPath swTrackL;
            AddRoundedRect(swTrackL, W - 74.0f, static_cast<REAL>(r4y + 9), 40.0f, 20.0f, 10.0f);
            SolidBrush swBrL(g_cfg.notifyOnLoad ? Color(255, 255, 92, 168) : Color(70, 255, 255, 255));
            g.FillPath(&swBrL, &swTrackL);
            g.FillEllipse(&knobBr, g_cfg.notifyOnLoad ? (W - 52.0f) : (W - 72.0f), static_cast<REAL>(r4y + 11), 16.0f, 16.0f);

            // Row 5: Overlay hotkey rebind
            int r5y = 408;
            addRect(UI_REBIND_KEY, 22, r5y, W - 44, 38);
            GraphicsPath r5p;
            AddRoundedRect(r5p, 22.0f, static_cast<REAL>(r5y), W - 44.0f, 38.0f, 6.0f);
            SolidBrush r5bg(g_waitingForKey ? Color(65, 255, 92, 168) : (g_hoverId == UI_REBIND_KEY ? Color(48, 255, 255, 255) : Color(20, 255, 255, 255)));
            g.FillPath(&r5bg, &r5p);
            if (g_waitingForKey) {
                Pen waitPen(Color(210, 255, 92, 168), 1.3f);
                g.DrawPath(&waitPen, &r5p);
            }
            g.DrawString(LText(L"Tecla do menu", L"Overlay Hotkey", L"Tecla del men\u00FA"),
                -1, &fRow, RectF(34.0f, static_cast<REAL>(r5y), 190.0f, 38.0f), &sfLeft, &whiteBr);

            std::wstring keyText = g_waitingForKey
                ? std::wstring(LText(L"Pressione uma tecla...", L"Press any key...", L"Pulsa una tecla..."))
                : (L"[  " + VkToKeyName(g_cfg.toggleKey) + L"  ]");
            g.DrawString(keyText.c_str(), -1, &fRowBold, RectF(W - 210.0f, static_cast<REAL>(r5y), 176.0f, 38.0f), &sfRight, &pinkBr);

            int by = 462;
            addRect(UI_BTN_TEST, 22, by, W - 44, 40);
            GraphicsPath btnP;
            AddRoundedRect(btnP, 22.0f, static_cast<REAL>(by), W - 44.0f, 40.0f, 8.0f);
            LinearGradientBrush ctaBr(PointF(22.0f, static_cast<REAL>(by)), PointF(W - 22.0f, static_cast<REAL>(by)),
                g_hoverId == UI_BTN_TEST ? Color(255, 255, 118, 185) : Color(255, 236, 72, 153),
                g_hoverId == UI_BTN_TEST ? Color(255, 186, 108, 255) : Color(255, 147, 51, 234));
            g.FillPath(&ctaBr, &btnP);

            const wchar_t* platName = g_cfg.style == PlatformStyle::Mare ? L"MAR\u00C9"
                : (g_cfg.style == PlatformStyle::Mirage ? L"MIRAGE"
                : (g_cfg.style == PlatformStyle::Radio99 ? L"RADIO 99"
                : (g_cfg.style == PlatformStyle::XboxSeries ? L"XBOX SERIES"
                : (g_cfg.style == PlatformStyle::PlayStation5 ? L"PS5" : L"STEAM"))));
            wchar_t testLabel[96];
            std::swprintf(testLabel, 96,
                LText(L"TESTAR NOTIFICA\u00C7\u00C3O (%s)", L"TEST NOTIFICATION (%s)", L"PROBAR NOTIFICACI\u00D3N (%s)"),
                platName);
            g.DrawString(testLabel, -1, &fBtn, RectF(22.0f, static_cast<REAL>(by), W - 44.0f, 40.0f), &sfCenter, &whiteBr);
        } else {
            // Achievements tab: summary + filters + scrollable list
            float totalPct = (55 > 0) ? (static_cast<float>(unlockedCount) * 100.0f / 55.0f) : 0.0f;
            wchar_t sumLeft[96];
            std::swprintf(sumLeft, 96,
                LText(L"%d / 55 desbloqueadas (%.1f%%)", L"%d / 55 unlocked (%.1f%%)", L"%d / 55 desbloqueados (%.1f%%)"),
                unlockedCount, totalPct);
            g.DrawString(sumLeft, -1, &fRowBold, RectF(22.0f, 108.0f, 340.0f, 20.0f), &sfLeft, &whiteBr);

            wchar_t sumRight[64];
            std::swprintf(sumRight, 64, L"Gamerscore: %d / %d G", earnedGs, totalGs);
            g.DrawString(sumRight, -1, &fHint, RectF(W - 240.0f, 108.0f, 218.0f, 20.0f), &sfRight, &pinkBr);

            // Overall progress bar
            GraphicsPath overallBgP;
            AddRoundedRect(overallBgP, 22.0f, 134.0f, W - 44.0f, 7.0f, 3.5f);
            SolidBrush overallBg(Color(45, 255, 255, 255));
            g.FillPath(&overallBg, &overallBgP);
            if (unlockedCount > 0) {
                float fillW = std::max(7.0f, (W - 44.0f) * (static_cast<float>(unlockedCount) / 55.0f));
                GraphicsPath overallFgP;
                AddRoundedRect(overallFgP, 22.0f, 134.0f, fillW, 7.0f, 3.5f);
                LinearGradientBrush overallFg(PointF(22.0f, 134.0f), PointF(22.0f + fillW, 134.0f),
                    Color(255, 236, 72, 153), Color(255, 168, 85, 247));
                g.FillPath(&overallFg, &overallFgP);
            }

            // Filter chips
            int lockedCount = 55 - unlockedCount - inProgressCount;
            wchar_t fLbl0[48], fLbl1[48], fLbl2[48], fLbl3[48];
            std::swprintf(fLbl0, 48, LText(L"Todas (%d)", L"All (%d)", L"Todas (%d)"), 55);
            std::swprintf(fLbl1, 48, LText(L"Feitas (%d)", L"Unlocked (%d)", L"Hechos (%d)"), unlockedCount);
            std::swprintf(fLbl2, 48, LText(L"Progresso (%d)", L"Progress (%d)", L"Progreso (%d)"), inProgressCount);
            std::swprintf(fLbl3, 48, LText(L"Bloqueadas (%d)", L"Locked (%d)", L"Bloqueados (%d)"), lockedCount);
            const wchar_t* fLbls[4] = { fLbl0, fLbl1, fLbl2, fLbl3 };
            const int fIds[4] = { UI_FILTER_ALL, UI_FILTER_UNLOCKED, UI_FILTER_PROGRESS, UI_FILTER_LOCKED };
            int chipW = (W - 44 - 18) / 4;
            int chipY = 150;
            for (int i = 0; i < 4; ++i) {
                int cxp = 22 + i * (chipW + 6);
                addRect(fIds[i], cxp, chipY, chipW, 26);
                bool active = (static_cast<int>(g_achFilter) == i);
                bool hovered = (g_hoverId == fIds[i]);
                GraphicsPath cp;
                AddRoundedRect(cp, static_cast<REAL>(cxp), static_cast<REAL>(chipY), static_cast<REAL>(chipW), 26.0f, 6.0f);
                SolidBrush cBg(active ? Color(255, 248, 244, 255) : (hovered ? Color(55, 255, 92, 168) : Color(24, 255, 255, 255)));
                g.FillPath(&cBg, &cp);
                g.DrawString(fLbls[i], -1, &fSection, RectF(static_cast<REAL>(cxp), static_cast<REAL>(chipY), static_cast<REAL>(chipW), 26.0f),
                    &sfCenter, active ? &darkTxt : &whiteBr);
            }

            // Filter and sort rows: Unlocked first -> In Progress (highest % first) -> Locked (by id)
            std::vector<AchViewRow> visibleRows;
            for (const auto& r : allRows) {
                if (g_achFilter == AchFilter::Unlocked && !r.unlocked) continue;
                if (g_achFilter == AchFilter::InProgress && (r.unlocked || r.percent == 0u)) continue;
                if (g_achFilter == AchFilter::Locked && (r.unlocked || r.percent > 0u)) continue;
                visibleRows.push_back(r);
            }
            std::stable_sort(visibleRows.begin(), visibleRows.end(), [](const AchViewRow& a, const AchViewRow& b) {
                int ga = a.unlocked ? 0 : (a.percent > 0u ? 1 : 2);
                int gb = b.unlocked ? 0 : (b.percent > 0u ? 1 : 2);
                if (ga != gb) return ga < gb;
                int ta = static_cast<int>(a.meta->tier);
                int tb = static_cast<int>(b.meta->tier);
                if (ta != tb) return ta > tb;
                if (a.meta->gamerscore != b.meta->gamerscore) return a.meta->gamerscore > b.meta->gamerscore;
                if (ga == 1 && a.percent != b.percent) return a.percent > b.percent;
                return a.id < b.id;
            });

            const int listX = 22;
            const int listY = 186;
            const int listW = W - 54;
            const int listH = H - 236;
            const int itemH = 56;
            const int itemGap = 6;
            int totalContentH = static_cast<int>(visibleRows.size()) * (itemH + itemGap);
            g_achMaxScroll = std::max(0, totalContentH - listH);
            g_achScrollY = std::max(0, std::min(g_achScrollY, g_achMaxScroll));

            StringFormat sfTrimLeft;
            sfTrimLeft.SetTrimming(StringTrimmingEllipsisCharacter);
            sfTrimLeft.SetFormatFlags(StringFormatFlagsNoWrap);
            Font fCardTitle(&ff, 13.0f, FontStyleBold, UnitPixel);
            Font fCardDesc(&ff, 11.0f, FontStyleRegular, UnitPixel);
            Font fCardMeta(&ff, 10.5f, FontStyleBold, UnitPixel);

            GraphicsState clipState = g.Save();
            g.SetClip(RectF(static_cast<REAL>(listX), static_cast<REAL>(listY), static_cast<REAL>(listW), static_cast<REAL>(listH)));

            if (visibleRows.empty()) {
                g.DrawString(LText(L"Nenhuma conquista neste filtro.", L"No achievements in this filter.", L"Sin logros en este filtro."),
                    -1, &fRow, RectF(static_cast<REAL>(listX), static_cast<REAL>(listY + 40), static_cast<REAL>(listW), 30.0f), &sfCenter, &mutedBr);
            } else {
                for (size_t i = 0; i < visibleRows.size(); ++i) {
                    int iy = listY + static_cast<int>(i) * (itemH + itemGap) - g_achScrollY;
                    if (iy + itemH < listY || iy > listY + listH) continue;

                    const auto& row = visibleRows[i];
                    bool isRareRow = (row.meta->tier == TrophyTier::Gold || row.meta->tier == TrophyTier::Platinum || row.meta->gamerscore >= 90);
                    GraphicsPath cardP;
                    AddRoundedRect(cardP, static_cast<REAL>(listX), static_cast<REAL>(iy), static_cast<REAL>(listW), static_cast<REAL>(itemH), 8.0f);
                    Color bgCol = row.unlocked
                        ? (isRareRow ? Color(74, 212, 160, 28) : Color(55, 34, 194, 96))
                        : (row.percent > 0u ? Color(46, 236, 72, 153) : Color(22, 255, 255, 255));
                    SolidBrush cardBg(bgCol);
                    g.FillPath(&cardBg, &cardP);
                    Color bdCol = row.unlocked
                        ? (isRareRow ? Color(195, 245, 197, 66) : Color(120, 74, 222, 128))
                        : (row.percent > 0u ? Color(115, 255, 92, 168) : Color(32, 255, 255, 255));
                    Pen cardBd(bdCol, isRareRow && row.unlocked ? 1.4f : 1.0f);
                    g.DrawPath(&cardBd, &cardP);

                    float icx = static_cast<REAL>(listX + 8);
                    float icy = static_cast<REAL>(iy + 7);
                    Bitmap* rowBmp = GetAchievementIcon(row.id);
                    if (rowBmp) {
                        if (row.unlocked && isRareRow) {
                            Pen gGlow(Color(150, 245, 197, 66), 2.6f);
                            g.DrawRectangle(&gGlow, icx - 1.5f, icy - 1.5f, 45.0f, 45.0f);
                        }
                        DrawIconImage(g, rowBmp, icx, icy, 42.0f, 42.0f, 6.0f, !row.unlocked && row.percent == 0u, row.unlocked ? 1.0f : (row.percent > 0u ? 0.90f : 0.55f));
                        GraphicsPath icEdgeP;
                        AddRoundedRect(icEdgeP, icx, icy, 42.0f, 42.0f, 6.0f);
                        Pen icEdge(row.unlocked ? (isRareRow ? Color(230, 245, 197, 66) : Color(190, 74, 222, 128))
                            : (row.percent > 0u ? Color(200, 255, 92, 168) : Color(70, 255, 255, 255)), 1.3f);
                        g.DrawPath(&icEdge, &icEdgeP);
                        if (!row.unlocked && row.percent > 0u) {
                            GraphicsPath pTag;
                            AddRoundedRect(pTag, icx + 4.0f, icy + 27.0f, 34.0f, 14.0f, 4.0f);
                            SolidBrush pBg(Color(220, 236, 72, 153));
                            g.FillPath(&pBg, &pTag);
                            wchar_t pBuf[16];
                            std::swprintf(pBuf, 16, L"%u%%", row.percent);
                            g.DrawString(pBuf, -1, &fCardMeta, RectF(icx + 4.0f, icy + 27.0f, 34.0f, 14.0f), &sfCenter, &whiteBr);
                        }
                    } else if (row.unlocked) {
                        SolidBrush icBg(Color(255, 26, 168, 76));
                        g.FillEllipse(&icBg, icx + 3.0f, icy + 3.0f, 36.0f, 36.0f);
                        Pen chk(Color(255, 255, 255, 255), 2.4f);
                        g.DrawLine(&chk, icx + 13.0f, icy + 21.0f, icx + 19.0f, icy + 27.0f);
                        g.DrawLine(&chk, icx + 19.0f, icy + 27.0f, icx + 29.0f, icy + 15.0f);
                    } else if (row.percent > 0u) {
                        SolidBrush icBg(Color(255, 38, 24, 48));
                        g.FillEllipse(&icBg, icx + 3.0f, icy + 3.0f, 36.0f, 36.0f);
                        Pen trk(Color(60, 255, 255, 255), 3.0f);
                        g.DrawEllipse(&trk, icx + 6.0f, icy + 6.0f, 30.0f, 30.0f);
                        Pen arc(Color(255, 255, 92, 168), 3.0f);
                        g.DrawArc(&arc, icx + 6.0f, icy + 6.0f, 30.0f, 30.0f, -90.0f, 360.0f * (static_cast<float>(row.percent) / 100.0f));
                        wchar_t pBuf[16];
                        std::swprintf(pBuf, 16, L"%u%%", row.percent);
                        g.DrawString(pBuf, -1, &fCardMeta, RectF(icx + 3.0f, icy + 3.0f, 36.0f, 36.0f), &sfCenter, &whiteBr);
                    } else {
                        SolidBrush icBg(Color(35, 255, 255, 255));
                        g.FillEllipse(&icBg, icx + 3.0f, icy + 3.0f, 36.0f, 36.0f);
                        Pen lk(Color(150, 190, 185, 205), 1.8f);
                        g.DrawRectangle(&lk, icx + 15.0f, icy + 20.0f, 12.0f, 10.0f);
                        g.DrawArc(&lk, icx + 17.0f, icy + 14.0f, 8.0f, 10.0f, 180.0f, 180.0f);
                    }

                    std::wstring tW = Utf8ToWide(CatalogName(row.id));
                    std::wstring dW = Utf8ToWide(CatalogDesc(row.id));
                    SolidBrush titleBr(row.unlocked || row.percent > 0u ? Color(255, 250, 248, 255) : Color(185, 210, 205, 222));
                    SolidBrush descBr(row.unlocked || row.percent > 0u ? Color(220, 195, 190, 210) : Color(135, 165, 160, 180));
                    g.DrawString(tW.c_str(), -1, &fCardTitle, RectF(static_cast<REAL>(listX + 56), static_cast<REAL>(iy + 8), static_cast<REAL>(listW - 196), 20.0f), &sfTrimLeft, &titleBr);
                    g.DrawString(dW.c_str(), -1, &fCardDesc, RectF(static_cast<REAL>(listX + 56), static_cast<REAL>(iy + 30), static_cast<REAL>(listW - 196), 18.0f), &sfTrimLeft, &descBr);

                    // Right column: timestamp / progress bar + gamerscore or trophy tier
                    if (row.unlocked) {
                        std::wstring tsW = FormatShortTimestamp(row.timestamp);
                        SolidBrush okBr(Color(255, 134, 239, 172));
                        g.DrawString(tsW.c_str(), -1, &fCardDesc, RectF(static_cast<REAL>(listX + listW - 136), static_cast<REAL>(iy + 9), 124.0f, 18.0f), &sfRight, &okBr);
                    } else if (row.percent > 0u) {
                        float bx = static_cast<REAL>(listX + listW - 118);
                        float bw = 106.0f;
                        GraphicsPath bBgP;
                        AddRoundedRect(bBgP, bx, static_cast<REAL>(iy + 14), bw, 7.0f, 3.5f);
                        SolidBrush bBg(Color(55, 255, 255, 255));
                        g.FillPath(&bBg, &bBgP);
                        float fw = std::max(6.0f, bw * (static_cast<float>(row.percent) / 100.0f));
                        GraphicsPath bFgP;
                        AddRoundedRect(bFgP, bx, static_cast<REAL>(iy + 14), fw, 7.0f, 3.5f);
                        SolidBrush bFg(Color(255, 255, 92, 168));
                        g.FillPath(&bFg, &bFgP);
                    }

                    wchar_t valBuf[48];
                    if (g_cfg.style == PlatformStyle::PlayStation5) {
                        const wchar_t* tierName = L"Bronze";
                        if (row.meta->tier == TrophyTier::Silver) tierName = LText(L"Prata", L"Silver", L"Plata");
                        else if (row.meta->tier == TrophyTier::Gold) tierName = LText(L"Ouro", L"Gold", L"Oro");
                        else if (row.meta->tier == TrophyTier::Platinum) tierName = LText(L"Platina", L"Platinum", L"Platino");
                        std::swprintf(valBuf, 48, L"%s", tierName);
                    } else if (row.meta->gamerscore > 0) {
                        std::swprintf(valBuf, 48, L"%d G", row.meta->gamerscore);
                    } else {
                        std::swprintf(valBuf, 48, LText(L"Platina", L"Platinum", L"Platino"));
                    }
                    g.DrawString(valBuf, -1, &fCardMeta, RectF(static_cast<REAL>(listX + listW - 126), static_cast<REAL>(iy + 31), 114.0f, 18.0f), &sfRight, &mutedBr);
                }
            }
            g.Restore(clipState);

            // Scrollbar track & thumb
            if (g_achMaxScroll > 0) {
                float sbX = static_cast<REAL>(W - 26);
                GraphicsPath sbTrack;
                AddRoundedRect(sbTrack, sbX, static_cast<REAL>(listY), 5.0f, static_cast<REAL>(listH), 2.5f);
                SolidBrush sbTrkBr(Color(35, 255, 255, 255));
                g.FillPath(&sbTrkBr, &sbTrack);

                float ratio = static_cast<float>(listH) / static_cast<float>(totalContentH);
                float thumbH = std::max(28.0f, static_cast<float>(listH) * ratio);
                float thumbY = static_cast<REAL>(listY) + (static_cast<float>(g_achScrollY) / static_cast<float>(g_achMaxScroll)) * (static_cast<float>(listH) - thumbH);
                GraphicsPath sbThumb;
                AddRoundedRect(sbThumb, sbX, thumbY, 5.0f, thumbH, 2.5f);
                SolidBrush sbThBr(Color(210, 255, 92, 168));
                g.FillPath(&sbThBr, &sbThumb);
            }
        }

        // Footer
        g.DrawLine(&divPen, 22.0f, static_cast<REAL>(H - 40), W - 22.0f, static_cast<REAL>(H - 40));
        wchar_t statsBuf[64];
        std::swprintf(statsBuf, 64,
            LText(L"Desbloqueadas: %d / 55", L"Unlocked: %d / 55", L"Desbloqueados: %d / 55"), unlockedCount);
        g.DrawString(statsBuf, -1, &fHint, RectF(22.0f, static_cast<REAL>(H - 34), 210.0f, 22.0f), &sfLeft, &mutedBr);
        std::wstring keyNameW = VkToKeyName(g_cfg.toggleKey);
        wchar_t closeHint[64];
        std::swprintf(closeHint, 64,
            LText(L"%s / ESC  FECHAR", L"%s / ESC  CLOSE", L"%s / ESC  CERRAR"),
            keyNameW.c_str());
        g.DrawString(closeHint,
            -1, &fHint, RectF(W - 205.0f, static_cast<REAL>(H - 34), 183.0f, 22.0f), &sfRight, &mutedBr);
    }

    RECT winRc{};
    GetWindowRect(hwnd, &winRc);
    POINT ptDst{ winRc.left, winRc.top };
    SIZE sz{ W, H };
    POINT ptSrc{ 0, 0 };
    BLENDFUNCTION bf{};
    bf.BlendOp = AC_SRC_OVER;
    bf.SourceConstantAlpha = 255;
    bf.AlphaFormat = AC_SRC_ALPHA;
    UpdateLayeredWindow(hwnd, screenDc, &ptDst, &sz, memDc, &ptSrc, 0, &bf, ULW_ALPHA);

    SelectObject(memDc, oldBmp);
    DeleteObject(bmp);
    DeleteDC(memDc);
    ReleaseDC(nullptr, screenDc);
}

static int HitTestUi(int x, int y) {
    for (const auto& r : g_uiRects) {
        if (x >= r.x && x <= r.x + r.w && y >= r.y && y <= r.y + r.h) {
            return r.id;
        }
    }
    return 0;
}

static void CloseConfigOverlay(bool restoreGameFocus) {
    g_waitingForKey = false;
    if (g_configHwnd && IsWindowVisible(g_configHwnd)) {
        ShowWindow(g_configHwnd, SW_HIDE);
    }
    if (g_backdropHwnd && IsWindowVisible(g_backdropHwnd)) {
        ShowWindow(g_backdropHwnd, SW_HIDE);
    }
    if (g_gameDisabledByOverlay && g_gameHwnd && IsWindow(g_gameHwnd)) {
        EnableWindow(g_gameHwnd, TRUE);
        g_gameDisabledByOverlay = false;
    }
    if (restoreGameFocus && g_gameHwnd && IsWindow(g_gameHwnd) && !IsIconic(g_gameHwnd)) {
        SetForegroundWindow(g_gameHwnd);
    }
}

static void OpenConfigOverlay() {
    HWND game = RefreshGameMainWindow();
    if (!game || IsIconic(game) || GetForegroundWindow() != game) return;

    SyncOverlayOwners(game);
    RECT grc = GetGameRect();
    int gw = grc.right - grc.left;
    int gh = grc.bottom - grc.top;

    // Disable game window so mouse clicks, camera and keyboard stay blocked while config is open
    EnableWindow(game, FALSE);
    g_gameDisabledByOverlay = true;
    ClipCursor(nullptr);
    while (ShowCursor(TRUE) < 0) {}

    if (g_backdropHwnd) {
        SetWindowPos(g_backdropHwnd, HWND_TOP, grc.left, grc.top, gw, gh, SWP_SHOWWINDOW);
    }
    if (g_configHwnd) {
        ResizeConfigWindowForTab(g_configHwnd);
        ShowWindow(g_configHwnd, SW_SHOW);
        DrawConfigOverlay(g_configHwnd);
        SetForegroundWindow(g_configHwnd);
        SetFocus(g_configHwnd);
    }
}

static LRESULT CALLBACK BackdropWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_LBUTTONDOWN || msg == WM_RBUTTONDOWN) {
        CloseConfigOverlay(true);
        return 0;
    }
    if (msg == WM_KEYDOWN && wp == VK_ESCAPE) {
        CloseConfigOverlay(true);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

static LRESULT CALLBACK ConfigWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_MOUSEMOVE: {
            int mx = static_cast<int>(static_cast<short>(LOWORD(lp)));
            int my = static_cast<int>(static_cast<short>(HIWORD(lp)));
            int hit = HitTestUi(mx, my);
            if (hit != g_hoverId) {
                g_hoverId = hit;
                DrawConfigOverlay(hwnd);
            }
            return 0;
        }
        case WM_LBUTTONDOWN: {
            int mx = static_cast<int>(static_cast<short>(LOWORD(lp)));
            int my = static_cast<int>(static_cast<short>(HIWORD(lp)));
            int hit = HitTestUi(mx, my);
            if (hit == UI_STYLE_MARE) { g_waitingForKey = false; g_cfg.style = PlatformStyle::Mare; SaveConfig(); DrawConfigOverlay(hwnd); }
            else if (hit == UI_STYLE_MIRAGE) { g_waitingForKey = false; g_cfg.style = PlatformStyle::Mirage; SaveConfig(); DrawConfigOverlay(hwnd); }
            else if (hit == UI_STYLE_RADIO) { g_waitingForKey = false; g_cfg.style = PlatformStyle::Radio99; SaveConfig(); DrawConfigOverlay(hwnd); }
            else if (hit == UI_STYLE_XBOX) { g_waitingForKey = false; g_cfg.style = PlatformStyle::XboxSeries; SaveConfig(); DrawConfigOverlay(hwnd); }
            else if (hit == UI_STYLE_PS5) { g_waitingForKey = false; g_cfg.style = PlatformStyle::PlayStation5; SaveConfig(); DrawConfigOverlay(hwnd); }
            else if (hit == UI_STYLE_STEAM) { g_waitingForKey = false; g_cfg.style = PlatformStyle::Steam; SaveConfig(); DrawConfigOverlay(hwnd); }
            else if (hit == UI_REBIND_KEY) {
                g_waitingForKey = !g_waitingForKey;
                DrawConfigOverlay(hwnd);
            }
            else if (hit == UI_CYCLE_LANG) {
                g_cfg.lang = static_cast<LangMode>((static_cast<int>(g_cfg.lang) + 1) % 4);
                SaveConfig();
                DrawConfigOverlay(hwnd);
            } else if (hit == UI_TOGGLE_SOUND) {
                g_cfg.playSound = !g_cfg.playSound;
                SaveConfig();
                DrawConfigOverlay(hwnd);
            } else if (hit == UI_TOGGLE_PROGRESS) {
                g_cfg.showProgress = !g_cfg.showProgress;
                SaveConfig();
                DrawConfigOverlay(hwnd);
            } else if (hit == UI_TOGGLE_NOTIFY_LOAD) {
                g_cfg.notifyOnLoad = !g_cfg.notifyOnLoad;
                SaveConfig();
                DrawConfigOverlay(hwnd);
            } else if (hit == UI_TAB_SETTINGS) {
                g_activeTab = ConfigTab::Settings;
                ResizeConfigWindowForTab(hwnd);
                DrawConfigOverlay(hwnd);
            } else if (hit == UI_TAB_ACHIEVEMENTS) {
                g_activeTab = ConfigTab::Achievements;
                g_achScrollY = 0;
                ResizeConfigWindowForTab(hwnd);
                DrawConfigOverlay(hwnd);
            } else if (hit == UI_FILTER_ALL) { g_achFilter = AchFilter::All; g_achScrollY = 0; DrawConfigOverlay(hwnd); }
            else if (hit == UI_FILTER_UNLOCKED) { g_achFilter = AchFilter::Unlocked; g_achScrollY = 0; DrawConfigOverlay(hwnd); }
            else if (hit == UI_FILTER_PROGRESS) { g_achFilter = AchFilter::InProgress; g_achScrollY = 0; DrawConfigOverlay(hwnd); }
            else if (hit == UI_FILTER_LOCKED) { g_achFilter = AchFilter::Locked; g_achScrollY = 0; DrawConfigOverlay(hwnd); }
            else if (hit == UI_BTN_TEST) {
                EnqueueTestToast();
            } else if (hit == UI_BTN_CLOSE) {
                CloseConfigOverlay(true);
            } else if (my < 54) {
                ReleaseCapture();
                SendMessageW(hwnd, WM_NCLBUTTONDOWN, HTCAPTION, 0);
            }
            return 0;
        }
        case WM_MOUSEWHEEL: {
            if (g_activeTab == ConfigTab::Achievements && g_achMaxScroll > 0) {
                short delta = GET_WHEEL_DELTA_WPARAM(wp);
                int step = (delta > 0) ? -56 : 56;
                g_achScrollY = std::max(0, std::min(g_achMaxScroll, g_achScrollY + step));
                DrawConfigOverlay(hwnd);
            }
            return 0;
        }
        case WM_SYSKEYDOWN:
        case WM_KEYDOWN:
            if (g_waitingForKey) {
                if (wp == VK_ESCAPE) {
                    g_waitingForKey = false;
                    DrawConfigOverlay(hwnd);
                    return 0;
                }
                if (wp != VK_SHIFT && wp != VK_CONTROL && wp != VK_MENU &&
                    wp != VK_LSHIFT && wp != VK_RSHIFT && wp != VK_LCONTROL && wp != VK_RCONTROL &&
                    wp != VK_LMENU && wp != VK_RMENU && wp != VK_LWIN && wp != VK_RWIN &&
                    wp >= 0x08 && wp <= 0xFE) {
                    g_cfg.toggleKey = static_cast<int>(wp);
                    g_waitingForKey = false;
                    g_hotkeyCooldownTick = GetTickCount() + 350;
                    SaveConfig();
                    DrawConfigOverlay(hwnd);
                }
                return 0;
            }
            if (wp == VK_ESCAPE) {
                CloseConfigOverlay(true);
                return 0;
            }
            if (g_activeTab == ConfigTab::Achievements && g_achMaxScroll > 0) {
                int step = 0;
                if (wp == VK_DOWN) step = 62;
                else if (wp == VK_UP) step = -62;
                else if (wp == VK_NEXT) step = 248;
                else if (wp == VK_PRIOR) step = -248;
                if (step != 0) {
                    g_achScrollY = std::max(0, std::min(g_achMaxScroll, g_achScrollY + step));
                    DrawConfigOverlay(hwnd);
                    return 0;
                }
            }
            break;
        case WM_SHOWWINDOW:
            if (wp) DrawConfigOverlay(hwnd);
            break;
        case WM_CLOSE:
            CloseConfigOverlay(true);
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

static DWORD WINAPI OverlayThread(LPVOID) {
    Gdiplus::GdiplusStartupInput gsi;
    ULONG_PTR gdiToken = 0;
    Gdiplus::GdiplusStartup(&gdiToken, &gsi, nullptr);

    WNDCLASSEXW wcToast{};
    wcToast.cbSize = sizeof(wcToast);
    wcToast.lpfnWndProc = DefWindowProcW;
    wcToast.hInstance = g_hModule;
    wcToast.lpszClassName = L"GtaviAchToastOverlayClass";
    RegisterClassExW(&wcToast);

    g_toastHwnd = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW,
        wcToast.lpszClassName, L"", WS_POPUP,
        0, 0, 440, 96, nullptr, nullptr, g_hModule, nullptr);

    g_pauseCardHwnd = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW,
        wcToast.lpszClassName, L"", WS_POPUP,
        0, 0, 420, 114, nullptr, nullptr, g_hModule, nullptr);

    WNDCLASSEXW wcBackdrop{};
    wcBackdrop.cbSize = sizeof(wcBackdrop);
    wcBackdrop.lpfnWndProc = BackdropWndProc;
    wcBackdrop.hInstance = g_hModule;
    wcBackdrop.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wcBackdrop.hbrBackground = static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH));
    wcBackdrop.lpszClassName = L"GtaviAchBackdropClass";
    RegisterClassExW(&wcBackdrop);

    g_backdropHwnd = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TOOLWINDOW,
        wcBackdrop.lpszClassName, L"", WS_POPUP,
        0, 0, 100, 100, nullptr, nullptr, g_hModule, nullptr);
    if (g_backdropHwnd) {
        SetLayeredWindowAttributes(g_backdropHwnd, 0, 130, LWA_ALPHA);
    }

    WNDCLASSEXW wcCfg{};
    wcCfg.cbSize = sizeof(wcCfg);
    wcCfg.lpfnWndProc = ConfigWndProc;
    wcCfg.hInstance = g_hModule;
    wcCfg.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wcCfg.lpszClassName = L"GtaviAchConfigWindowClass";
    RegisterClassExW(&wcCfg);

    const int cfgW = 440;
    const int cfgH = 562;
    int cx = (GetSystemMetrics(SM_CXSCREEN) - cfgW) / 2;
    int cy = (GetSystemMetrics(SM_CYSCREEN) - cfgH) / 2;
    g_configHwnd = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TOOLWINDOW,
        wcCfg.lpszClassName, L"GTAVI Achievement Notifier",
        WS_POPUP,
        cx, cy, cfgW, cfgH, nullptr, nullptr, g_hModule, nullptr);

    bool showing = false;
    ToastItem activeItem{};
    DWORD showStartTick = 0;
    bool prevToggle = false;
    HWND lastSyncedGame = nullptr;
    RECT renderedPauseRect{};
    int renderedPauseFocusId = 0;
    PlatformStyle renderedPauseStyle = g_cfg.style;

    while (InterlockedCompareExchange(&g_running, 1, 1) == 1) {
        MSG msg;
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }

        HWND game = RefreshGameMainWindow();
        if (game && game != lastSyncedGame) {
            SyncOverlayOwners(game);
            lastSyncedGame = game;
        }

        bool gameFocused = IsGameForeground();
        bool cfgVisible = (g_configHwnd && IsWindowVisible(g_configHwnd));

        if (cfgVisible) {
            if (!gameFocused) {
                CloseConfigOverlay(false);
                cfgVisible = false;
            } else {
                ClipCursor(nullptr);
            }
        }

        auto request = g_pauseMenu.Poll();
        g_menuLanguage.store(EffectiveLang());
        if (g_openAchievements.exchange(false)) request = PauseMenu::Action::Achievements;
        if (request != PauseMenu::Action::None && gameFocused && !cfgVisible && g_configHwnd) {
            g_activeTab = request == PauseMenu::Action::Settings ? ConfigTab::Settings : ConfigTab::Achievements;
            g_achScrollY = 0;
            g_hoverId = 0;
            OpenConfigOverlay();
            LogLine(g_activeTab == ConfigTab::Settings ? "Pause menu requested settings." : "Pause menu requested achievements.");
        }
        bool curToggle = (!g_waitingForKey && GetTickCount() >= g_hotkeyCooldownTick)
            ? ((GetAsyncKeyState(g_cfg.toggleKey) & 0x8000) != 0)
            : false;
        if (request == PauseMenu::Action::None && curToggle && !prevToggle && g_configHwnd) {
            if (cfgVisible) {
                CloseConfigOverlay(true);
            } else if (gameFocused) {
                OpenConfigOverlay();
            }
        }
        prevToggle = curToggle;

        if (!showing && gameFocused) {
            EnterCriticalSection(&g_lock);
            if (!g_toastQueue.empty()) {
                activeItem = g_toastQueue.front();
                g_toastQueue.pop_front();
                showing = true;
                showStartTick = GetTickCount();
            }
            LeaveCriticalSection(&g_lock);

            if (showing) {
                PlayPlatformUnlockSound(g_cfg.style, activeItem.tier, activeItem.isRare, activeItem.isProgress);
                SetWindowPos(g_toastHwnd, HWND_TOPMOST, 0, 0, 0, 0,
                    SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
            }
        }

        if (showing) {
            DWORD elapsed = GetTickCount() - showStartTick;
            DWORD dur = activeItem.isProgress
                ? static_cast<DWORD>(std::min(g_cfg.durationMs, 3800))
                : static_cast<DWORD>(g_cfg.durationMs);
            if (elapsed >= dur) {
                ShowWindow(g_toastHwnd, SW_HIDE);
                showing = false;
            } else if (!gameFocused) {
                if (IsWindowVisible(g_toastHwnd)) ShowWindow(g_toastHwnd, SW_HIDE);
            } else {
                if (!IsWindowVisible(g_toastHwnd)) {
                    SetWindowPos(g_toastHwnd, HWND_TOPMOST, 0, 0, 0, 0,
                        SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
                }
                float enterT = std::min(1.0f, elapsed / 460.0f);
                float exitT = (elapsed > dur - 450) ? std::min(1.0f, (elapsed - (dur - 450)) / 450.0f) : 0.0f;
                float alpha = 1.0f;
                if (elapsed < 260) alpha = elapsed / 260.0f;
                else if (elapsed > dur - 420) alpha = (dur - elapsed) / 420.0f;
                RenderToastFrame(g_toastHwnd, activeItem, g_cfg.style, alpha, enterT, exitT);
            }
        }

        int focusId = CurrentPauseFocus();
        if (g_pauseCardHwnd) {
            if (focusId >= 1 && focusId <= 55 && gameFocused && !cfgVisible && !showing) {
                const RECT bounds = GetGameRect();
                if (!EqualRect(&bounds, &renderedPauseRect) || focusId != renderedPauseFocusId || g_cfg.style != renderedPauseStyle || !IsWindowVisible(g_pauseCardHwnd)) {
                    if (!RenderPauseFocusCard(g_pauseCardHwnd, focusId, bounds) || CurrentPauseFocus() != focusId) {
                        ShowWindow(g_pauseCardHwnd, SW_HIDE);
                        Sleep(16);
                        continue;
                    }
                    renderedPauseRect = bounds;
                    SetWindowPos(g_pauseCardHwnd, HWND_TOPMOST, 0, 0, 0, 0,
                        SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
                    renderedPauseFocusId = focusId;
                    renderedPauseStyle = g_cfg.style;
                }
            } else if (IsWindowVisible(g_pauseCardHwnd)) {
                ShowWindow(g_pauseCardHwnd, SW_HIDE);
                renderedPauseFocusId = 0;
            }
        }

        Sleep(16);
    }

    CloseConfigOverlay(false);
    if (g_toastHwnd) DestroyWindow(g_toastHwnd);
    if (g_pauseCardHwnd) DestroyWindow(g_pauseCardHwnd);
    if (g_configHwnd) DestroyWindow(g_configHwnd);
    if (g_backdropHwnd) DestroyWindow(g_backdropHwnd);
    ReleaseIconCache();
    Gdiplus::GdiplusShutdown(gdiToken);
    return 0;
}

static bool ProbeGameTextSection(uintptr_t baseAddr, uintptr_t* outTextStart, size_t* outTextSize) {
    __try {
        const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(baseAddr);
        if (dos->e_magic != IMAGE_DOS_SIGNATURE) return false;
        if (dos->e_lfanew <= 0 || dos->e_lfanew > 0x1000) return false;
        const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS64*>(baseAddr + dos->e_lfanew);
        if (nt->Signature != IMAGE_NT_SIGNATURE) return false;
        if (nt->OptionalHeader.SizeOfImage < 100u * 1024u * 1024u) return false;

        const auto* sec = IMAGE_FIRST_SECTION(nt);
        for (WORD i = 0; i < nt->FileHeader.NumberOfSections; ++i) {
            if (std::memcmp(sec[i].Name, ".text", 5) == 0 && sec[i].Misc.VirtualSize > 0x100000u) {
                *outTextStart = baseAddr + sec[i].VirtualAddress;
                *outTextSize = sec[i].Misc.VirtualSize;
                return true;
            }
        }
        return false;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}

static bool FindGameTextSection(uintptr_t* outTextStart, size_t* outTextSize) {
    HMODULE mods[1024]{};
    DWORD needed = 0;
    if (EnumProcessModulesEx(GetCurrentProcess(), mods, sizeof(mods), &needed, LIST_MODULES_64BIT)) {
        DWORD count = needed / sizeof(HMODULE);
        for (DWORD i = 0; i < count; ++i) {
            MODULEINFO mi{};
            if (GetModuleInformation(GetCurrentProcess(), mods[i], &mi, sizeof(mi)) &&
                mi.SizeOfImage >= 100u * 1024u * 1024u) {
                if (ProbeGameTextSection(reinterpret_cast<uintptr_t>(mi.lpBaseOfDll), outTextStart, outTextSize)) {
                    return true;
                }
            }
        }
    }

    MEMORY_BASIC_INFORMATION mbi{};
    uintptr_t addr = 0x10000000ULL;
    while (addr < 0x7FFFFFFFFFFFULL && VirtualQuery(reinterpret_cast<LPCVOID>(addr), &mbi, sizeof(mbi))) {
        if (mbi.State == MEM_COMMIT &&
            (mbi.Protect == PAGE_READONLY || mbi.Protect == PAGE_EXECUTE_READ || mbi.Protect == PAGE_READWRITE || mbi.Protect == PAGE_EXECUTE_READWRITE) &&
            mbi.BaseAddress == mbi.AllocationBase) {
            if (ProbeGameTextSection(reinterpret_cast<uintptr_t>(mbi.BaseAddress), outTextStart, outTextSize)) {
                return true;
            }
        }
        uintptr_t next = reinterpret_cast<uintptr_t>(mbi.BaseAddress) + mbi.RegionSize;
        if (next <= addr) break;
        addr = next;
    }
    return false;
}

static uintptr_t FindAchievementWriteFunc(uintptr_t start, size_t size) {
    static const uint8_t kSig[] = {
        0x41, 0x57, 0x41, 0x56, 0x41, 0x54, 0x56, 0x57, 0x55, 0x53,
        0x48, 0x83, 0xEC, 0x50, 0x48, 0x89, 0xCE, 0xE8, 0x00, 0x00,
        0x00, 0x00, 0x8B, 0x96, 0xB0, 0x01, 0x00, 0x00, 0x48, 0x8B,
        0x48, 0x78, 0xE8, 0x00, 0x00, 0x00, 0x00, 0x48, 0x85, 0xC0,
        0x0F, 0x84
    };
    static const uint8_t kMask[] = {
        1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
        1, 1, 1, 1, 1, 1, 1, 1, 0, 0,
        0, 0, 1, 1, 1, 1, 1, 1, 1, 1,
        1, 1, 1, 0, 0, 0, 0, 1, 1, 1,
        1, 1
    };

    const size_t sigLen = sizeof(kSig);
    if (size < sigLen) return 0;

    const auto* mem = reinterpret_cast<const uint8_t*>(start);
    const size_t limit = size - sigLen;
    for (size_t i = 0; i <= limit; ++i) {
        if (mem[i] != 0x41 || mem[i + 1] != 0x57 || mem[i + 10] != 0x48 || mem[i + 13] != 0x50) {
            continue;
        }
        bool ok = true;
        for (size_t j = 0; j < sigLen; ++j) {
            if (kMask[j] && mem[i + j] != kSig[j]) {
                ok = false;
                break;
            }
        }
        if (ok) return start + i;
    }
    return 0;
}

static bool InstallTrampolineHook(uintptr_t targetAddr) {
    constexpr size_t kPatchSize = 14;
    auto* tramp = static_cast<uint8_t*>(VirtualAlloc(nullptr, 64, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!tramp) return false;

    std::memcpy(tramp, reinterpret_cast<const void*>(targetAddr), kPatchSize);
    tramp[kPatchSize + 0] = 0xFF;
    tramp[kPatchSize + 1] = 0x25;
    tramp[kPatchSize + 2] = 0x00;
    tramp[kPatchSize + 3] = 0x00;
    tramp[kPatchSize + 4] = 0x00;
    tramp[kPatchSize + 5] = 0x00;
    uint64_t returnAddr = targetAddr + kPatchSize;
    std::memcpy(tramp + kPatchSize + 6, &returnAddr, sizeof(returnAddr));

    g_origWriteAchievement = reinterpret_cast<WriteAchievementFn>(tramp);

    DWORD oldProt = 0;
    if (!VirtualProtect(reinterpret_cast<LPVOID>(targetAddr), kPatchSize, PAGE_EXECUTE_READWRITE, &oldProt)) {
        return false;
    }

    uint8_t patch[kPatchSize];
    patch[0] = 0xFF;
    patch[1] = 0x25;
    patch[2] = 0x00;
    patch[3] = 0x00;
    patch[4] = 0x00;
    patch[5] = 0x00;
    uint64_t detourAddr = reinterpret_cast<uint64_t>(&HookedWriteAchievementTask);
    std::memcpy(patch + 6, &detourAddr, sizeof(detourAddr));

    std::memcpy(reinterpret_cast<void*>(targetAddr), patch, kPatchSize);
    DWORD dummy = 0;
    VirtualProtect(reinterpret_cast<LPVOID>(targetAddr), kPatchSize, oldProt, &dummy);
    FlushInstructionCache(GetCurrentProcess(), reinterpret_cast<LPCVOID>(targetAddr), kPatchSize);
    FlushInstructionCache(GetCurrentProcess(), tramp, 64);
    return true;
}

static void InitPaths() {
    char exePath[MAX_PATH]{};
    if (GetModuleFileNameA(nullptr, exePath, MAX_PATH) == 0) return;
    std::string full(exePath);
    size_t slash = full.find_last_of("\\/");
    if (slash == std::string::npos) return;
    g_exeDir = full.substr(0, slash);

    size_t parentSlash = g_exeDir.find_last_of("\\/");
    if (parentSlash != std::string::npos) {
        std::string folderName = g_exeDir.substr(parentSlash + 1);
        if (_stricmp(folderName.c_str(), "bin") == 0 ||
            _stricmp(folderName.c_str(), "native") == 0) {
            g_parentDir = g_exeDir.substr(0, parentSlash);
        }
    }

    std::string rootDir = g_parentDir.empty() ? g_exeDir : g_parentDir;
    std::string logsDir = rootDir + "\\logs";
    CreateDirectoryA(logsDir.c_str(), nullptr);
    g_logPath = logsDir + "\\rage9-ach-notifier.log";
    g_iniPath = rootDir + "\\rage9_ach_notifier.ini";
    g_soundsDir = g_exeDir + "\\mods\\sounds";
    if (!g_parentDir.empty() && GetFileAttributesA(g_soundsDir.c_str()) == INVALID_FILE_ATTRIBUTES) {
        g_soundsDir = rootDir + "\\mods\\sounds";
    }
    g_iconsDir = g_exeDir + "\\mods\\icons";
    if (!g_parentDir.empty() && GetFileAttributesA(g_iconsDir.c_str()) == INVALID_FILE_ATTRIBUTES) {
        g_iconsDir = rootDir + "\\mods\\icons";
    }

    g_pauseMenu.Init(rootDir);
    LoadConfig();
    LoadExistingUnlocksFromFile(g_exeDir + "\\rage9-achievements-events.json");
    if (!g_parentDir.empty()) {
        LoadExistingUnlocksFromFile(g_parentDir + "\\rage9-achievements-events.json");
    }
    g_hadEmptyUnlocksAtBoot = g_unlocks.empty() && g_progress.empty();
}

static std::string FindHostAchievementsJson(const std::string& rootDir) {
    if (rootDir.empty()) return {};
    std::string dataDir = rootDir + "\\data";
    WIN32_FIND_DATAA fd{};
    HANDLE h = FindFirstFileA((dataDir + "\\*").c_str(), &fd);
    if (h == INVALID_HANDLE_VALUE) return {};

    std::string bestPath;
    FILETIME bestTime{};
    bool hasBest = false;
    do {
        if ((fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) == 0) continue;
        if (std::strcmp(fd.cFileName, ".") == 0 || std::strcmp(fd.cFileName, "..") == 0) continue;
        std::string candidate = dataDir + "\\" + fd.cFileName + "\\achievements.json";
        WIN32_FILE_ATTRIBUTE_DATA attr{};
        if (GetFileAttributesExA(candidate.c_str(), GetFileExInfoStandard, &attr)) {
            if (!hasBest || CompareFileTime(&attr.ftLastWriteTime, &bestTime) > 0) {
                bestTime = attr.ftLastWriteTime;
                bestPath = candidate;
                hasBest = true;
            }
        }
    } while (FindNextFileA(h, &fd));
    FindClose(h);
    return bestPath;
}

static bool ParseHostAchievementsJson(const std::string& path, std::vector<std::pair<int, uint32_t>>& outEntries) {
    outEntries.clear();
    FILE* f = nullptr;
    if (fopen_s(&f, path.c_str(), "rb") != 0 || !f) return false;
    std::fseek(f, 0, SEEK_END);
    long sz = std::ftell(f);
    if (sz <= 0 || sz > 4 * 1024 * 1024) {
        std::fclose(f);
        return false;
    }
    std::fseek(f, 0, SEEK_SET);
    std::string text(static_cast<size_t>(sz), '\0');
    size_t got = std::fread(&text[0], 1, static_cast<size_t>(sz), f);
    std::fclose(f);
    text.resize(got);

    size_t entriesPos = text.find("\"entries\"");
    if (entriesPos == std::string::npos) return false;
    size_t pos = text.find('{', entriesPos);
    if (pos == std::string::npos) return false;
    ++pos;

    while (pos < text.size()) {
        while (pos < text.size() && (text[pos] == ' ' || text[pos] == '\t' || text[pos] == '\r' || text[pos] == '\n' || text[pos] == ',')) {
            ++pos;
        }
        if (pos >= text.size() || text[pos] == '}') break;
        if (text[pos] != '"') {
            ++pos;
            continue;
        }
        size_t keyEnd = text.find('"', pos + 1);
        if (keyEnd == std::string::npos) break;
        std::string key = text.substr(pos + 1, keyEnd - pos - 1);
        size_t objStart = text.find('{', keyEnd + 1);
        if (objStart == std::string::npos) break;
        size_t objEnd = text.find('}', objStart + 1);
        if (objEnd == std::string::npos) break;

        char* endPtr = nullptr;
        long numId = std::strtol(key.c_str(), &endPtr, 10);
        if (endPtr && *endPtr == '\0' && numId >= 1 && numId <= 55 && kCatalog[numId].name) {
            std::string body = text.substr(objStart, objEnd - objStart + 1);
            size_t pctKey = body.find("\"percent\"");
            if (pctKey != std::string::npos) {
                size_t colon = body.find(':', pctKey + 9);
                if (colon != std::string::npos) {
                    size_t v = colon + 1;
                    while (v < body.size() && (body[v] == ' ' || body[v] == '\t')) ++v;
                    char* numEnd = nullptr;
                    unsigned long pct = std::strtoul(body.c_str() + v, &numEnd, 10);
                    if (numEnd != body.c_str() + v && pct >= 1ul && pct <= 100ul) {
                        outEntries.emplace_back(static_cast<int>(numId), static_cast<uint32_t>(pct));
                    }
                }
            }
        }
        pos = objEnd + 1;
    }
    return true;
}

static void SeedHostAchievementsSilent(const std::vector<std::pair<int, uint32_t>>& entries) {
    bool changed = false;
    EnterCriticalSection(&g_lock);
    for (const auto& kv : entries) {
        int numId = kv.first;
        uint32_t pct = kv.second;
        char idBuf[16];
        std::snprintf(idBuf, sizeof(idBuf), "%d", numId);
        std::string idStr(idBuf);
        std::string nameStr = kCatalog[numId].name;

        bool alreadyUnlocked = false;
        for (const auto& u : g_unlocks) {
            if (u.id == idStr || u.name == nameStr) {
                alreadyUnlocked = true;
                break;
            }
        }
        if (pct >= 100u) {
            if (!alreadyUnlocked) {
                g_unlocks.push_back({ idStr, nameStr, GetUtcIso8601() });
                g_progress.erase(
                    std::remove_if(g_progress.begin(), g_progress.end(),
                        [&](const ProgressRecord& p) { return p.id == idStr; }),
                    g_progress.end());
                changed = true;
            }
        } else if (!alreadyUnlocked) {
            ProgressRecord* existing = nullptr;
            for (auto& p : g_progress) {
                if (p.id == idStr) {
                    existing = &p;
                    break;
                }
            }
            if (!existing) {
                g_progress.push_back({ idStr, nameStr, pct, GetUtcIso8601() });
                changed = true;
            } else if (pct > existing->percent) {
                existing->percent = pct;
                existing->updatedAt = GetUtcIso8601();
                changed = true;
            }
        }
    }
    if (changed) {
        WriteEventsJson(g_exeDir);
        if (!g_parentDir.empty() && g_parentDir != g_exeDir) {
            WriteEventsJson(g_parentDir);
        }
    }
    g_startupSyncFinished = true;
    LeaveCriticalSection(&g_lock);
}

static DWORD WINAPI HostAchievementsWatcherThread(LPVOID) {
    std::string rootDir = g_parentDir.empty() ? g_exeDir : g_parentDir;
    std::string jsonPath;
    FILETIME lastWrite{};
    DWORD lastSize = 0;
    bool seeded = false;

    while (InterlockedCompareExchange(&g_running, 1, 1) == 1) {
        if (jsonPath.empty()) {
            jsonPath = FindHostAchievementsJson(rootDir);
            if (jsonPath.empty()) {
                Sleep(1500);
                continue;
            }
            char msg[320];
            std::snprintf(msg, sizeof(msg), "Watching host achievements file: %s", jsonPath.c_str());
            LogLine(msg);
        }

        WIN32_FILE_ATTRIBUTE_DATA attr{};
        if (GetFileAttributesExA(jsonPath.c_str(), GetFileExInfoStandard, &attr)) {
            bool modified = !seeded ||
                CompareFileTime(&attr.ftLastWriteTime, &lastWrite) != 0 ||
                attr.nFileSizeLow != lastSize;
            if (modified) {
                std::vector<std::pair<int, uint32_t>> entries;
                if (ParseHostAchievementsJson(jsonPath, entries)) {
                    lastWrite = attr.ftLastWriteTime;
                    lastSize = attr.nFileSizeLow;
                    if (!seeded) {
                        SeedHostAchievementsSilent(entries);
                        seeded = true;
                    } else {
                        for (const auto& kv : entries) {
                            char idBuf[16];
                            std::snprintf(idBuf, sizeof(idBuf), "%d", kv.first);
                            RecordAchievementCall(idBuf, kv.second);
                        }
                    }
                }
            }
        }
        Sleep(500);
    }
    return 0;
}

static DWORD WINAPI HookWorkerThread(LPVOID) {
    InitPaths();
    LogLine("GTAVI Achievement Notifier initialized.");

    HANDLE uiThread = CreateThread(nullptr, 0, OverlayThread, nullptr, 0, nullptr);
    if (uiThread) CloseHandle(uiThread);

    HANDLE hostWatchThread = CreateThread(nullptr, 0, HostAchievementsWatcherThread, nullptr, 0, nullptr);
    if (hostWatchThread) CloseHandle(hostWatchThread);

    uintptr_t textStart = 0;
    size_t textSize = 0;
    for (int attempt = 0; attempt < 240; ++attempt) {
        if (FindGameTextSection(&textStart, &textSize)) break;
        Sleep(500);
    }

    if (textStart == 0) {
        LogLine("Timed out waiting for guest .text section.");
        return 0;
    }

    uintptr_t target = FindAchievementWriteFunc(textStart, textSize);
    if (target == 0) {
        LogLine("Could not locate rlAchievementWriteTask::Start AOB.");
        return 0;
    }

    char buf[128];
    std::snprintf(buf, sizeof(buf), "Hooked rlAchievementWriteTask::Start at 0x%llX", static_cast<unsigned long long>(target));
    if (InstallTrampolineHook(target)) {
        LogLine(buf);
    } else {
        LogLine("Failed to install trampoline hook.");
    }
    return 0;
}

} // namespace

extern "C" __declspec(dllexport) int __cdecl GTAVI_ReadCatalogV1(MenuCatalog* out) {
    const auto language = g_menuLanguage.load();
    if (!out || language == LangMode::Auto) return static_cast<int>(language);
    EnterCriticalSection(&g_lock);
    for (int id = 1; id <= 55; ++id) {
        auto& item = out->items[id - 1];
        item = {CatalogName(id, language), CatalogDesc(id, language), 0, kCatalog[id].gamerscore, false};
        char key[4];
        std::snprintf(key, sizeof(key), "%d", id);
        for (const auto& u : g_unlocks) {
            if (u.id == key || u.name == kCatalog[id].name) {
                item.unlocked = true;
                item.percent = 100;
                break;
            }
        }
        if (!item.unlocked) {
            for (const auto& p : g_progress) {
                if (p.id == key) { item.percent = p.percent; break; }
            }
        }
    }
    LeaveCriticalSection(&g_lock);
    return static_cast<int>(language);
}

extern "C" __declspec(dllexport) int __cdecl GTAVI_ReadCatalogV2(MenuCatalogV2* out) {
    const auto language = g_menuLanguage.load();
    if (!out || language == LangMode::Auto) return static_cast<int>(language);
    EnterCriticalSection(&g_lock);
    out->activeStyle = static_cast<int>(g_cfg.style);
    for (int id = 1; id <= 55; ++id) {
        auto& item = out->items[id - 1];
        const bool isMythic = (kCatalog[id].tier == TrophyTier::Platinum);
        const bool isRare = (isMythic || kCatalog[id].tier == TrophyTier::Gold || kCatalog[id].gamerscore >= 90);
        item = {
            id,
            CatalogName(id, language),
            CatalogDesc(id, language),
            "",
            0,
            kCatalog[id].gamerscore,
            static_cast<int>(kCatalog[id].tier),
            false,
            isRare,
            isMythic
        };
        char key[4];
        std::snprintf(key, sizeof(key), "%d", id);
        for (const auto& u : g_unlocks) {
            if (u.id == key || u.name == kCatalog[id].name) {
                item.unlocked = true;
                item.percent = 100;
                item.timestamp = u.timestamp.c_str();
                break;
            }
        }
        if (!item.unlocked) {
            for (const auto& p : g_progress) {
                if (p.id == key) { item.percent = p.percent; break; }
            }
        }
    }
    LeaveCriticalSection(&g_lock);
    return static_cast<int>(language);
}

extern "C" __declspec(dllexport) void __cdecl GTAVI_SetPauseFocusV1(int achievementId) {
    g_pauseFocus.store(achievementId >= 1 && achievementId <= 55
        ? (GetTickCount64() << 8) | static_cast<unsigned>(achievementId) : 0);
}

extern "C" __declspec(dllexport) void __cdecl GTAVI_OpenAchievementsV1() {
    g_openAchievements.store(true);
}

BOOL WINAPI DllMain(HINSTANCE hinst, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        g_hModule = hinst;
        DisableThreadLibraryCalls(hinst);
        InitializeCriticalSection(&g_lock);
        HANDLE th = CreateThread(nullptr, 0, HookWorkerThread, nullptr, 0, nullptr);
        if (th) CloseHandle(th);
    } else if (reason == DLL_PROCESS_DETACH) {
        InterlockedExchange(&g_running, 0);
        DeleteCriticalSection(&g_lock);
    }
    return TRUE;
}
