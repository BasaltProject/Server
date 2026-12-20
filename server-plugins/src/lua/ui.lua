local raw, encode, decode, core = ...
local check, read, register = core.check, core.read, core.register
local Player = core.Player

local Menu = {}
Menu.__index = Menu

function basalt.menu(title, rows)
    return setmetatable({ handle = check(raw.menu_create(title, rows or 3), "menu") }, Menu)
end

function Menu:set(slot, item, options, on_click)
    if type(options) == "function" then
        options, on_click = nil, options
    end
    options = options or {}
    local lore = options.lore
    if type(lore) == "table" then
        lore = table.concat(lore, "\n")
    end
    local token = on_click
            and register(function(ctx)
                on_click({ player = core.player(raw.menu_click_player(ctx)), slot = slot })
            end)
        or 0
    check(raw.menu_set(self.handle, slot, item, options.name, lore, token), "menu set")
end

function Menu:open(player)
    check(raw.menu_open(self.handle, player.handle), "menu open")
end

local Container = {}
Container.__index = Container

function basalt.container_menu(spec)
    return setmetatable({ handle = check(raw.container_menu_create(encode(spec)), "container_menu") }, Container)
end

function Container:set(slot, item, on_click)
    local token = on_click
            and register(function(ctx)
                local info = read("click", raw.container_menu_click_info(ctx))
                local click = {
                    player = core.player(info.player),
                    slot = info.slot,
                    button = info.button,
                    mode = info.mode,
                }
                function click.replace(item_value)
                    check(raw.container_menu_click_result(ctx, encode(item_value)), "replace")
                end
                on_click(click)
            end)
        or 0
    check(raw.container_menu_set(self.handle, slot, item == nil and encode(nil) or encode(item), token), "container set")
end

function Container:clear()
    check(raw.container_menu_clear(self.handle), "container clear")
end

function Container:open(player)
    check(raw.container_menu_open(self.handle, player.handle), "container open")
end

function Container:close(player)
    local status = raw.container_menu_close(self.handle, player.handle)
    if status ~= -1 then
        check(status, "container close")
    end
end

local function answer(name, on_answer)
    return register(function(ctx)
        local result = read(name, raw.value_result(ctx))
        result.player = core.player(result.player)
        on_answer(result)
    end)
end

function Player:form(spec, on_answer)
    local token = answer("form", function(result)
        result.button = result.button + 1
        on_answer(result)
    end)
    return check(raw.form_open(self.handle, encode(spec), token), "form")
end

function Player:close_form()
    local status = raw.form_close(self.handle)
    if status ~= -1 then
        check(status, "close_form")
    end
end

function Player:dialog(dialog, on_answer)
    local token = answer("dialog", on_answer)
    return check(raw.dialog_show(self.handle, dialog, token), "dialog")
end

function Player:clear_dialog()
    check(raw.dialog_clear(self.handle), "clear_dialog")
end

function Player:window(spec)
    return check(raw.window_open(self.handle, encode(spec)), "window")
end

function Player:window_info()
    return read("window_info", raw.window_info(self.handle))
end

function Player:update_window(spec)
    check(raw.window_update(self.handle, encode(spec)), "update_window")
end

function Player:close_window()
    local status = raw.window_close(self.handle)
    if status ~= -1 then
        check(status, "close_window")
    end
end

function Player:merchant(spec)
    check(raw.merchant_open(self.handle, encode(spec)), "merchant")
end
