local raw, encode, decode, core = ...
local check, read = core.check, core.read

local Inventory = {}

function Inventory:__index(key)
    local method = Inventory[key]
    if method then
        return method
    end
    if key == "size" then
        return check(raw.inventory_size(rawget(self, "handle")), key)
    end
end

function Inventory:get(slot)
    local status, bytes = raw.inventory_get(self.handle, slot)
    check(status, "get")
    return decode(bytes)
end

function Inventory:set(slot, item)
    check(raw.inventory_set(self.handle, slot, encode(item)), "set")
end

function Inventory:add(item)
    return check(raw.inventory_add(self.handle, encode(item)), "add")
end

function Inventory:count(id)
    return check(raw.inventory_count(self.handle, id), "count")
end

function Inventory:clear()
    check(raw.inventory_clear(self.handle), "clear")
end

function Inventory:release()
    raw.inventory_release(self.handle)
end

function core.Player:inventory()
    return setmetatable({ handle = check(raw.inventory_of_player(self.handle), "inventory") }, Inventory)
end
