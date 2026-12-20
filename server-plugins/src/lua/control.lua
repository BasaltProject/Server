local raw, encode, decode, core = ...
local check, read, register, pack = core.check, core.read, core.register, core.pack

local function call(operation, args)
    return read(operation, raw.server_call(operation, args and encode(args) or nil))
end

basalt.settings = {}

function basalt.settings.keys()
    return call("settings.keys")
end

function basalt.settings.get(key)
    return call("settings.get", { key = key })
end

function basalt.settings.set(key, value)
    return call("settings.set", { key = key, value = tostring(value) })
end

basalt.tick = {}

function basalt.tick.rate(rate)
    if rate == nil then
        return call("tick.rate")
    end
    call("tick.set_rate", { rate = rate })
end

function basalt.tick.frozen(frozen)
    if frozen == nil then
        return call("tick.frozen")
    end
    call("tick.set_frozen", { frozen = frozen })
end

function basalt.tick.step(count)
    return call("tick.step", { count = count or 1 })
end

function basalt.tick.sprint(count)
    return call("tick.sprint", { count = count })
end

function basalt.tick.stop_sprint()
    return call("tick.stop_sprint")
end

function basalt.tick.pace()
    return call("tick.pace")
end

function basalt.tick.times()
    return call("tick.times")
end

basalt.access = {}

function basalt.access.is_banned(who)
    return call("access.is_banned", { who = who })
end

function basalt.access.is_whitelisted(who)
    return call("access.is_whitelisted", { who = who })
end

function basalt.access.is_operator(who)
    return call("access.is_operator", { who = who })
end

function basalt.access.known(who)
    return call("access.known", { who = who })
end

function basalt.access.statistic(uuid, key, value)
    if value == nil then
        return call("access.statistic", { uuid = uuid, key = key })
    end
    return call("access.set_statistic", { uuid = uuid, key = key, value = value })
end

function basalt.access.last_death(uuid)
    return call("access.last_death", { uuid = uuid })
end

basalt.stopwatch = {}

function basalt.stopwatch.list()
    return call("stopwatches.list")
end

function basalt.stopwatch.create(id)
    return call("stopwatches.create", { id = id })
end

function basalt.stopwatch.restart(id)
    return call("stopwatches.restart", { id = id })
end

function basalt.stopwatch.remove(id)
    return call("stopwatches.remove", { id = id })
end

function basalt.stopwatch.elapsed(id)
    return call("stopwatches.elapsed", { id = id })
end

function basalt.fill(text, player)
    local status, filled = raw.placeholder_fill(text, player and player.handle or 0)
    check(status, "fill")
    return filled
end

function basalt.lookup_profile(name, on_answer)
    local token = register(function(ctx)
        on_answer(read("profile", raw.value_result(ctx)))
    end)
    return check(raw.profile_lookup(name, token), "lookup_profile")
end

function basalt.say(text, args, audience)
    local flags = 0
    audience = audience or { "players" }
    for _, who in ipairs(audience) do
        flags = flags | (who == "players" and 1 or who == "console" and 2 or 0)
    end
    return check(raw.server_broadcast(text, pack(args), flags), "say")
end
