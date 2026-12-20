local raw, encode, decode = ...

local callbacks, tokens = {}, 0
local function register(fn)
    assert(type(fn) == "function", "a function is expected")
    tokens = tokens + 1
    callbacks[tokens] = fn
    return tokens
end

local ABSENT = -1
local errors = { [-1] = "not found", [-2] = "no longer valid", [-3] = "invalid argument", [-4] = "permission denied" }
local function check(status, what)
    if status < 0 then
        error(what .. ": " .. (errors[status] or status), 3)
    end
    return status
end

local function pack(args)
    if not args then
        return nil
    end
    local parts, count = {}, 0
    for key, value in pairs(args) do
        parts[#parts + 1] = string.pack("<s4s4", tostring(key), tostring(value))
        count = count + 1
    end
    return string.pack("<I4", count) .. table.concat(parts)
end

local function read(what, status, bytes)
    if status == ABSENT then
        return nil
    end
    check(status, what)
    return decode(bytes)
end

local Player = {}
local players = setmetatable({}, { __mode = "v" })

local function player(handle)
    if not handle or handle <= 0 then
        return nil
    end
    local found = players[handle]
    if not found then
        found = setmetatable({ handle = handle }, Player)
        players[handle] = found
    end
    return found
end

function Player:__index(key)
    local method = Player[key]
    if method then
        return method
    end
    local handle = rawget(self, "handle")
    if key == "name" then
        local status, name = raw.player_name(handle)
        check(status, key)
        return name
    end
    if key == "uuid" then
        local status, uuid = raw.player_uuid(handle)
        check(status, key)
        return uuid
    end
    return read(key, raw.player_get(handle, key))
end

function Player:__newindex(key, value)
    check(raw.player_set(self.handle, key, encode(value)), key)
end

function Player:send(text, args)
    check(raw.player_send(self.handle, text, pack(args)), "send")
end

function Player:action_bar(text, args)
    check(raw.player_action_bar(self.handle, text, pack(args)), "action_bar")
end

function Player:kick(text, args)
    check(raw.player_kick(self.handle, text, pack(args)), "kick")
end

function Player:teleport(x, y, z, options)
    options = options or {}
    check(raw.player_teleport(self.handle, options.world, x, y, z, options.yaw or 0, options.pitch or 0), "teleport")
end

function Player:effect(id, ticks, amplifier)
    check(raw.player_effect(self.handle, id, ticks, amplifier or 0), "effect")
end

function Player:call(operation, ...)
    local args = select("#", ...) > 0 and encode({ ... }) or nil
    return read(operation, raw.player_call(self.handle, operation, args))
end

local Event = {}

function Event:__index(key)
    local method = Event[key]
    if method then
        return method
    end
    local ctx = rawget(self, "ctx")
    if key == "player" then
        return player(raw.event_player(ctx))
    end
    if key == "name" then
        local status, name = raw.event_name(ctx)
        check(status, key)
        return name
    end
    if key == "cancelled" then
        return check(raw.event_cancelled(ctx), key) == 1
    end
    if key == "payload" then
        return read(key, raw.event_payload(ctx))
    end
    return read(key, raw.event_get(ctx, key))
end

function Event:__newindex(key, value)
    if key == "cancelled" then
        check(raw.event_cancel(self.ctx, value and true or false), key)
    else
        check(raw.event_set(self.ctx, key, encode(value)), key)
    end
end

function Event:cancel(message, args)
    if message then
        check(raw.event_cancel_with(self.ctx, message, pack(args)), "cancel")
    else
        check(raw.event_cancel(self.ctx, true), "cancel")
    end
end

local Command = {}

function Command:__index(key)
    local method = Command[key]
    if method then
        return method
    end
    local ctx = rawget(self, "ctx")
    if key == "sender" then
        local status, name = raw.command_source_name(ctx)
        check(status, key)
        return name
    end
    if key == "console" then
        return raw.command_is_console(ctx) == 1
    end
    if key == "player" then
        return player(raw.command_source_player(ctx))
    end
end

function Command:reply(text, args)
    check(raw.command_reply(self.ctx, text, pack(args)), "reply")
end

function Command:arg(name)
    local status, value = raw.command_arg_i64(self.ctx, name)
    if status == 0 then
        return value
    end
    status, value = raw.command_arg_f64(self.ctx, name)
    if status == 0 then
        return value
    end
    status, value = raw.command_arg_bool(self.ctx, name)
    if status == 0 then
        return value == 1
    end
    status, value = raw.command_arg_str(self.ctx, name)
    if status >= 0 then
        return value
    end
end

local priorities = { lowest = 0, low = 1, normal = 2, high = 3, highest = 4 }

basalt = { raw = raw, log = {} }

function basalt.on(name, options, fn)
    if type(options) == "function" then
        options, fn = {}, options
    end
    if name == "plugin.enable" or name == "plugin.disable" then
        check(raw.event_on(name, 2, register(function() fn() end)), name)
        return
    end
    local priority = priorities[options.priority or "normal"] or error("unknown priority", 2)
    local flags = (options.post and 1 or 0) | (options.cancelled and 2 or 0)
    local filter = options.filter and encode(options.filter) or nil
    local token = register(function(ctx) fn(setmetatable({ ctx = ctx }, Event)) end)
    check(raw.event_on_ex(name, priority, flags, filter, token), name)
end

function basalt.emit(name, value)
    return check(raw.event_emit(name, encode(value)), name)
end

function basalt.command(spec, options, fn)
    if type(options) == "function" then
        options, fn = {}, options
    end
    local token = register(function(ctx) fn(setmetatable({ ctx = ctx }, Command)) end)
    check(raw.command_register(spec, options.permission, token), spec)
end

local Task = {}
Task.__index = Task

function Task:cancel()
    raw.task_cancel(self.handle)
end

function basalt.after(ticks, fn)
    return setmetatable({ handle = check(raw.task_after(ticks, register(function() fn() end)), "after") }, Task)
end

function basalt.every(ticks, fn)
    return setmetatable({ handle = check(raw.task_every(ticks, ticks, register(function() fn() end)), "every") }, Task)
end

function basalt.player(name)
    return player(raw.player_by_name(name))
end

function basalt.players()
    local _, handles = raw.players_online()
    for index, handle in ipairs(handles) do
        handles[index] = player(handle)
    end
    return handles
end

function basalt.broadcast(text, args)
    return check(raw.server_broadcast(text, pack(args), 1), "broadcast")
end

function basalt.server_info()
    return read("server_info", raw.server_info())
end

function basalt.server_call(operation, args)
    return read(operation, raw.server_call(operation, args and encode(args) or nil))
end

for level, name in ipairs({ "debug", "info", "warn", "error" }) do
    basalt.log[name] = function(message)
        raw.log(level - 1, tostring(message))
    end
end

local core = { register = register, check = check, pack = pack, read = read, player = player, Player = Player }

return function(token, ctx)
    local fn = callbacks[token]
    if fn then
        fn(ctx)
    end
end, core
