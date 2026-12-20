local raw, encode, decode, core = ...
local check, read, register = core.check, core.read, core.register
local Player = core.Player

local Packet = {}

function Packet:__index(key)
    local method = Packet[key]
    if method then
        return method
    end
    local ctx = rawget(self, "ctx")
    if key == "player" then
        return core.player(raw.packet_ctx_player(ctx))
    end
    if key == "body" then
        local status, bytes = raw.packet_ctx_body(ctx)
        check(status, "body")
        return bytes
    end
    return read(key, raw.packet_ctx_info(ctx)) and read(key, raw.packet_ctx_info(ctx))[key]
end

function Packet:info()
    return read("packet", raw.packet_ctx_info(self.ctx))
end

function Packet:cancel()
    check(raw.packet_ctx_cancel(self.ctx), "cancel")
end

function Packet:set_body(bytes)
    check(raw.packet_ctx_set_body(self.ctx, bytes), "set_body")
end

basalt.packets = {}

function basalt.packets.listen(pattern, options, fn)
    if type(options) == "function" then
        options, fn = nil, options
    end
    local token = register(function(ctx)
        fn(setmetatable({ ctx = ctx }, Packet))
    end)
    local handle = check(raw.packet_listen(pattern, options and encode(options) or nil, token), pattern)
    return {
        handle = handle,
        remove = function()
            raw.packet_unlisten(handle)
        end,
    }
end

function basalt.packets.lookup(name)
    return read(name, raw.packet_lookup(name))
end

function basalt.channel(name, fn)
    local token = register(function(ctx)
        fn(setmetatable({ ctx = ctx }, Packet))
    end)
    check(raw.channel_listen(name, token), name)
end

function Player:send_channel(name, body)
    return check(raw.channel_send(self.handle, name, body), name) == 1
end

function Player:send_packet(name, body, intercept)
    return check(raw.packet_send(self.handle, name, body or "", intercept and 1 or 0), name) == 1
end

function Player:receive_packet(name, body, intercept)
    return check(raw.packet_receive(self.handle, name, body or "", intercept and 1 or 0), name) == 1
end
