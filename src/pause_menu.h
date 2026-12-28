#pragma once

#include <windows.h>
#include <string>
#include <string_view>

enum class LangMode : int { Auto = 0, PtBr = 1, En = 2, Es = 3 };

// VISE serializes the script's single storage key into scripts/.data/<script>.json.
// Only accept the three menu events. Never replay a previous session's requests.
class PauseMenu {
public:
    enum class Action { None, Settings, Achievements };

    void Init(const std::string& root) {
        FILETIME exitTime{}, kernel{}, user{};
        if (!GetProcessTimes(GetCurrentProcess(), &started, &exitTime, &kernel, &user)) return;
        const std::string script = root + "\\scripts\\gtavi_notifier.luau";
        if (GetFileAttributesA(script.c_str()) == INVALID_FILE_ATTRIBUTES) return;
        path = root + "\\scripts\\.data\\gtavi_notifier.json";
    }

    LangMode Language() const { return language; }

    Action Poll() {
        const ULONGLONG now = GetTickCount64();
        if (path.empty() || now < nextCheck) return Action::None;
        nextCheck = now + 200;
        WIN32_FILE_ATTRIBUTE_DATA info{};
        if (!GetFileAttributesExA(path.c_str(), GetFileExInfoStandard, &info)) {
            nextCheck = now + 1000;
            language = LangMode::Auto;
            return Action::None;
        }
        if (CompareFileTime(&info.ftLastWriteTime, &started) < 0 ||
            CompareFileTime(&info.ftLastWriteTime, &seen) <= 0 ||
            info.nFileSizeHigh || !info.nFileSizeLow || info.nFileSizeLow > 256) return Action::None;
        HANDLE file = CreateFileA(path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_DELETE,
                                  nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (file == INVALID_HANDLE_VALUE) return Action::None;
        char data[256];
        DWORD count = 0;
        const BOOL ok = ReadFile(file, data, sizeof(data), &count, nullptr);
        CloseHandle(file);
        if (!ok || count != info.nFileSizeLow) return Action::None;
        const auto action = Parse(std::string_view(data, count));
        seen = info.ftLastWriteTime;
        return action;
    }

    Action Parse(std::string_view message) {
        auto take = [&](std::string_view token) {
            const auto start = message.find_first_not_of(" \r\n\t");
            if (start == message.npos || message.substr(start, token.size()) != token) return false;
            message.remove_prefix(start + token.size());
            return true;
        };
        if (!take("{") || !take("\"menu\"") || !take(":") || !take("\"")) return Action::None;
        const auto end = message.find('"');
        if (end == message.npos) return Action::None;
        const auto value = message.substr(0, end);
        message.remove_prefix(end + 1);
        if (!take("}") || message.find_first_not_of(" \t\r\n") != message.npos || value == lastValue)
            return Action::None;
        LangMode mode;
        if (value.substr(0,3) == "pt:") mode = LangMode::PtBr;
        else if (value.substr(0,3) == "es:") mode = LangMode::Es;
        else if (value.substr(0,3) == "en:") mode = LangMode::En;
        else return Action::None;
        const auto split = value.find(':', 3);
        if (split == value.npos || split + 1 == value.size() ||
            value.find_first_not_of("0123456789", split+1) != value.npos) return Action::None;
        const auto page = value.substr(3, split-3);
        Action action = Action::None;
        if (page == "settings") action = Action::Settings;
        else if (page == "achievements") action = Action::Achievements;
        else if (page != "ready") return Action::None;
        language = mode;
        lastValue.assign(value);
        return action;
    }

private:
    std::string path, lastValue;
    FILETIME started{}, seen{};
    ULONGLONG nextCheck = 0;
    LangMode language = LangMode::Auto;
};
