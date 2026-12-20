local raw, encode, decode, core = ...
local check, read, register = core.check, core.read, core.register
local Player = core.Player

local function handle(name, value)
    if value == -1 then
        return nil
    end
    return check(value, name)
end

local Bar = {}
Bar.__index = Bar

function basalt.bossbar(spec)
    return setmetatable({ handle = check(raw.hud_bossbar_create(encode(spec)), "bossbar") }, Bar)
end

function basalt.bossbar_attach(id)
    local bar = handle("bossbar_attach", raw.hud_bossbar_attach(id))
    return bar and setmetatable({ handle = bar }, Bar) or nil
end

function Bar:update(spec)
    check(raw.hud_bossbar_update(self.handle, encode(spec)), "bossbar update")
end

function Bar:add(player)
    check(raw.hud_bossbar_player_add(self.handle, player.handle), "bossbar add")
end

function Bar:remove_player(player)
    check(raw.hud_bossbar_player_remove(self.handle, player.handle), "bossbar remove_player")
end

function Bar:players()
    return read("bossbar players", raw.hud_bossbar_players(self.handle))
end

function Bar:info()
    return read("bossbar info", raw.hud_bossbar_get(self.handle))
end

function Bar:remove()
    check(raw.hud_bossbar_remove(self.handle), "bossbar remove")
end

local Hologram = {}
Hologram.__index = Hologram

function basalt.hologram(world, text, x, y, z)
    local found = handle("hologram", raw.hud_hologram_create(world, text, x, y, z))
    return found and setmetatable({ handle = found }, Hologram) or nil
end

function Hologram:set(spec)
    check(raw.hud_hologram_set(self.handle, encode(spec)), "hologram set")
end

function Hologram:info()
    return read("hologram info", raw.hud_hologram_get(self.handle))
end

function Hologram:remove()
    check(raw.hud_hologram_remove(self.handle), "hologram remove")
end

local Npc = {}
Npc.__index = Npc

function basalt.npc(spec, on_click)
    local token = on_click
            and register(function(ctx)
                local clicked = read("npc click", raw.value_result(ctx))
                on_click({ player = basalt.player(clicked.player), uuid = clicked.uuid })
            end)
        or 0
    local found = handle("npc", raw.hud_npc_create(encode(spec), token))
    return found and setmetatable({ handle = found }, Npc) or nil
end

function Npc:set(spec)
    check(raw.hud_npc_set(self.handle, encode(spec)), "npc set")
end

function Npc:info()
    return read("npc info", raw.hud_npc_get(self.handle))
end

function Npc:item(slot)
    return read("npc item", raw.hud_npc_item(self.handle, slot))
end

function Npc:attribute(name)
    local status, value = raw.hud_npc_attribute(self.handle, name)
    check(status, "npc attribute")
    return value
end

function Npc:animate(action)
    check(raw.hud_npc_animate(self.handle, action), "npc animate")
end

function Npc:remove()
    check(raw.hud_npc_remove(self.handle), "npc remove")
end

local Board = {}
Board.__index = Board

function basalt.scoreboard()
    return setmetatable({ handle = check(raw.hud_scoreboard_create(), "scoreboard") }, Board)
end

function basalt.main_scoreboard()
    return setmetatable({ handle = check(raw.hud_scoreboard_main(), "scoreboard") }, Board)
end

function Board:objective(name, spec)
    check(raw.hud_objective_add(self.handle, name, spec and encode(spec) or encode({})), "objective")
end

function Board:remove_objective(name)
    check(raw.hud_objective_remove(self.handle, name), "remove_objective")
end

function Board:display(slot, objective)
    check(raw.hud_display_set(self.handle, slot, objective), "display")
end

function Board:score(entry, objective)
    local status, value = raw.hud_score_get(self.handle, entry, objective)
    if status == -1 then
        return nil
    end
    check(status, "score")
    return value
end

function Board:set_score(entry, objective, value)
    check(raw.hud_score_set(self.handle, entry, objective, value), "set_score")
end

function Board:reset_score(entry, objective)
    check(raw.hud_score_reset(self.handle, entry, objective), "reset_score")
end

function Board:team(name, spec)
    check(raw.hud_team_add(self.handle, name), "team")
    if spec then
        check(raw.hud_team_set(self.handle, name, encode(spec)), "team")
    end
end

function Board:remove_team(name)
    check(raw.hud_team_remove(self.handle, name), "remove_team")
end

function Board:join(team, entry)
    check(raw.hud_team_join(self.handle, team, entry), "join")
end

function Board:leave(team, entry)
    check(raw.hud_team_leave(self.handle, team, entry), "leave")
end

function Board:show(player)
    check(raw.hud_scoreboard_show(player.handle, self.handle), "show")
end

function Board:release()
    check(raw.hud_scoreboard_release(self.handle), "release")
end

function Player:hud(spec)
    if spec == nil then
        return read("hud", raw.hud_player_get(self.handle))
    end
    check(raw.hud_player_set(self.handle, encode(spec)), "hud")
end
