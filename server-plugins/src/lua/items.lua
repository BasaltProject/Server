local raw, encode, decode, core = ...
local check, read = core.check, core.read
local Player = core.Player

function Player:item_cooldown(id)
    return check(raw.item_cooldown(self.handle, id), "item_cooldown")
end

function Player:set_item_cooldown(id, ticks)
    check(raw.item_set_cooldown(self.handle, id, ticks), "set_item_cooldown")
end

function Player:knows_recipe(id)
    return check(raw.recipe_book_has(self.handle, id), "knows_recipe") == 1
end

function Player:learn_recipes(ids, learn)
    check(raw.recipe_book_set(self.handle, type(ids) == "table" and table.concat(ids, "\n") or ids, learn ~= false and 1 or 0), "learn_recipes")
end

local function json(value)
    local kind = type(value)
    if kind == "string" then
        return '"' .. value:gsub('[%c"\\]', function(c)
            return string.format("\\u%04x", c:byte())
        end) .. '"'
    elseif kind == "table" then
        if #value > 0 or next(value) == nil then
            local parts = {}
            for index, item in ipairs(value) do
                parts[index] = json(item)
            end
            return "[" .. table.concat(parts, ",") .. "]"
        end
        local parts = {}
        for key, item in pairs(value) do
            parts[#parts + 1] = json(tostring(key)) .. ":" .. json(item)
        end
        return "{" .. table.concat(parts, ",") .. "}"
    end
    return tostring(value)
end

basalt.recipes = {}

function basalt.recipes.add(id, definition)
    check(raw.recipe_add(id, type(definition) == "table" and json(definition) or definition), "recipe add")
end

function basalt.recipes.remove(id)
    check(raw.recipe_remove(id), "recipe remove")
end

function basalt.recipes.has(id)
    return check(raw.recipe_has(id), "recipe has") == 1
end

function basalt.recipes.list()
    return read("recipes", raw.recipe_ids())
end

function basalt.recipes.get(id)
    return read("recipe", raw.recipe_get(id))
end

function basalt.recipes.clear()
    check(raw.recipe_clear(), "recipe clear")
end

function basalt.recipes.reset()
    check(raw.recipe_reset(), "recipe reset")
end

basalt.loot = {}

function basalt.loot.tables()
    return read("loot tables", raw.loot_tables())
end

function basalt.loot.roll(table_id, spec)
    return read("loot roll", raw.loot_roll(table_id, spec and encode(spec) or nil))
end

function basalt.trades(profession, level, spec)
    return read("trades", raw.trades_roll(profession, level, spec and encode(spec) or nil))
end
