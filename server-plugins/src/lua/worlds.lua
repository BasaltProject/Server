local raw, encode, decode, core = ...
local check, read = core.check, core.read

local flags = {
    load = 1, notify = 2, resend = 4, generate = 8, save = 16, disk = 32, global = 64, ["break"] = 128, fire = 256,
}
basalt.flags = flags

local World = {}
local worlds = setmetatable({}, { __mode = "v" })

local function world(handle)
    if not handle or handle <= 0 then
        return nil
    end
    local found = worlds[handle]
    if not found then
        found = setmetatable({ handle = handle }, World)
        worlds[handle] = found
    end
    return found
end

function World:__index(key)
    local method = World[key]
    if method then
        return method
    end
    if key == "name" then
        local status, name = raw.world_name(rawget(self, "handle"))
        check(status, key)
        return name
    end
    return read(key, raw.world_get(rawget(self, "handle"), key))
end

function World:__newindex(key, value)
    check(raw.world_set(self.handle, key, encode(value)), key)
end

local function options(value)
    return value or flags.load
end

function World:block(x, y, z, mode)
    local status, text = raw.world_block_get(self.handle, x, y, z, options(mode))
    if status == -1 then
        return nil
    end
    check(status, "block")
    return text
end

function World:set_block(x, y, z, block, mode)
    check(raw.world_block_set(self.handle, x, y, z, block, options(mode)), "set_block")
end

function World:fill(from, to, block, mode)
    local state = raw.block_state_id(block)
    check(state, block)
    local status = raw.world_fill(self.handle, from[1], from[2], from[3], to[1], to[2], to[3], state, options(mode))
    return check(status, "fill")
end

function World:explode(x, y, z, power, mode, source)
    return raw.world_explode(self.handle, x, y, z, power, mode or 0, source or -1) == 1
end

function World:sound(id, x, y, z, volume, pitch, category)
    check(raw.world_sound(self.handle, id, category or "", x, y, z, volume or 1, pitch or 1, 0), "sound")
end

function World:particle(spec)
    check(raw.world_particle(self.handle, encode(spec)), "particle")
end

function World:call(operation, args)
    return read(operation, raw.world_call(self.handle, operation, encode(args or {})))
end

function World:entities(query)
    local status, handles = raw.entity_query(self.name, query and encode(query) or nil)
    if status == -1 then
        return {}
    end
    check(status, "entities")
    return handles
end

function World:spawn(kind, x, y, z, spawn)
    local handle = raw.entity_spawn(self.name, kind, x, y, z, spawn and encode(spawn) or nil)
    if handle == -1 then
        return nil
    end
    return basalt.entity(check(handle, "spawn"))
end

function basalt.world(name)
    return world(name and raw.world_by_name(name) or raw.world_default())
end

function basalt.worlds()
    local _, handles = raw.world_list()
    for index, handle in ipairs(handles) do
        handles[index] = world(handle)
    end
    return handles
end

function basalt.create_world(spec)
    return world(check(raw.world_create(encode(spec)), "create_world"))
end

function basalt.unload_world(name, save)
    check(raw.world_unload(name, save and flags.save or 0), "unload_world")
end

function core.Player:current_world()
    return basalt.world(self.world)
end

core.world = world

basalt.structures = {}

function basalt.structures.list()
    return read("structures", raw.structure_list())
end

function basalt.structures.get(id)
    local status, bytes = raw.structure_get(id)
    if status == -1 then
        return nil
    end
    check(status, "structure get")
    return bytes
end

function basalt.structures.put(id, nbt, mode)
    check(raw.structure_put(id, nbt, mode or 0), "structure put")
end

function basalt.structures.remove(id, mode)
    local status = raw.structure_remove(id, mode or 0)
    if status ~= -1 then
        check(status, "structure remove")
    end
end

function basalt.structures.place(structure, spec)
    local nbt = structure
    if not structure:find("\0", 1, true) then
        nbt = basalt.structures.get(structure) or error("unknown structure " .. structure, 2)
    end
    local status = raw.structure_place(nbt, encode(spec))
    if status == -1 then
        return false
    end
    check(status, "structure place")
    return true
end

function basalt.structures.scan(structure, spec)
    local nbt = structure
    if not structure:find("\0", 1, true) then
        nbt = basalt.structures.get(structure) or error("unknown structure " .. structure, 2)
    end
    return read("structure scan", raw.structure_scan(nbt, encode(spec or {})))
end

function World:capture_structure(x, y, z, size_x, size_y, size_z, mode)
    local status, nbt = raw.structure_capture(self.handle, x, y, z, size_x, size_y, size_z, mode or flags.load)
    if status == -1 then
        return nil
    end
    check(status, "capture_structure")
    return nbt
end
