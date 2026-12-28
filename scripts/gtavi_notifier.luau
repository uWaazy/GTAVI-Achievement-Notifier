-- Optional VISE GameUI adapter. Keep the script name: it identifies its storage file.
local ok, ui = pcall(require, "game_ui")
if not ok or type(ui) ~= "table" or not ui.settings or not ui.capabilities
    or type(ui.update) ~= "function" or not vise.storage or not vise.native
    or type(vise.native.available) ~= "function" or type(vise.joaat) ~= "function" then
    vise.log("[GTAVI Notifier] GameUI or storage unavailable")
    return
end

local labels = {
    pt = {"Configurar notificações", "Ver conquistas"},
    en = {"Configure notifications", "View achievements"},
    es = {"Configurar notificaciones", "Ver logros"},
}
local languages = {}
for code, tags in pairs({
    pt = {"pt", "pt-br", "pt-pt", "portuguese", "brazilian"},
    es = {"es", "es-es", "es-mx", "es_mx", "es-419", "es_419", "es-us", "es_us", "spanish", "mexican"},
}) do
    for _, tag in ipairs(tags) do
        languages[vise.joaat(tag) % 4294967296] = code
    end
end

local function gameLanguage()
    local success, hash = pcall(vise.native.call, "LOCALIZATION::GET_CURRENT_LANGUAGE", "->u32")
    if not success or type(hash) ~= "number" or hash == 0 then return nil end
    return languages[hash % 4294967296] or "en"
end

local section, language
local serial = 0
local function send(code, page)
    serial = serial + 1
    vise.storage.set("menu", code .. ":" .. page .. ":" .. tostring(serial))
end

local function register(code)
    if section then
        if not ui.settings.remove(section) then return end
        section, language = nil, nil
    end
    local id, err = ui.settings.section({title = "GTAVI Achievement Notifier"})
    if type(id) ~= "number" then
        vise.log("[GTAVI Notifier] " .. tostring(err))
        return
    end
    section = id
    for index, title in ipairs(labels[code]) do
        -- The current native API only exposes switches. Both edges activate the shortcut.
        local page = index == 1 and "settings" or "achievements"
        local previous = false
        local row, reason = ui.settings.row({
            section = id, kind = "toggle", label = title, value = false,
            on_change = function(value)
                local active = value == true or value == 1
                if active == previous then return end
                previous = active
                if section == id and language == code then send(code, page) end
            end,
        })
        if type(row) ~= "number" then
            vise.log("[GTAVI Notifier] " .. tostring(reason))
            if ui.settings.remove(id) then section = nil end
            return
        end
    end
    language = code
    send(code, "ready")
    vise.log("[GTAVI Notifier] Settings ready (" .. code .. ")")
end

local elapsed, retry = 1, 0
vise.on_tick(function(dt)
    ui.update()
    elapsed = elapsed + (dt or 0)
    if elapsed < 1 then return end
    elapsed = 0
    if ui.capabilities.settings ~= "native" or not vise.native.available() then return end
    local code = gameLanguage() or language or "en"
    if code ~= language then
        if retry > 0 then
            retry = retry - 1
        else
            register(code)
            if not language then retry = 9 end
        end
    end
end)
