local raw, encode, decode, core = ...
local check, read = core.check, core.read

local Entity = {}
local entities = setmetatable({}, { __mode = "v" })

local function entity(handle)
    if not handle or handle <= 0 then
        return nil
    end
    local found = entities[handle]
    if not found then
        found = setmetatable({ handle = handle }, Entity)
        entities[handle] = found
    end
    return found
end

function Entity:__index(key)
    local method = Entity[key]
    if method then
        return method
    end
    if key == "alive" then
        return check(raw.entity_alive(rawget(self, "handle")), key) == 1
    end
    if key == "id" then
        return check(raw.entity_id(rawget(self, "handle")), key)
    end
    return read(key, raw.entity_get(rawget(self, "handle"), key))
end

function Entity:__newindex(key, value)
    check(raw.entity_set(self.handle, key, encode(value)), key)
end

function Entity:position()
    local status, x, y, z = raw.entity_position(self.handle)
    check(status, "position")
    return x, y, z
end

function Entity:rotation()
    local status, yaw, pitch = raw.entity_rotation(self.handle)
    check(status, "rotation")
    return yaw, pitch
end

function Entity:teleport(x, y, z, options)
    check(raw.entity_teleport(self.handle, x, y, z, options and encode(options) or nil), "teleport")
end

function Entity:remove()
    check(raw.entity_remove(self.handle), "remove")
end

function Entity:call(operation, ...)
    local args = select("#", ...) > 0 and encode({ ... }) or nil
    return read(operation, raw.entity_call(self.handle, operation, args))
end

function Entity:release()
    raw.entity_release(self.handle)
end

function basalt.entity(handle)
    return entity(handle)
end

function basalt.entity_by_id(world_name, id)
    local handle = raw.entity_by_id(world_name, id)
    return handle > 0 and entity(handle) or nil
end

function core.Player:entity()
    return entity(check(raw.entity_of_player(self.handle), "entity"))
end

core.entity = entity
