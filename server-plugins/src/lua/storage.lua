local raw, encode, decode, core = ...
local check, read, pack = core.check, core.read, core.pack

basalt.config = setmetatable({}, {
    __index = function(_, key)
        return read(key, raw.config_value(key))
    end,
    __call = function(_, key, default)
        local value = read(key, raw.config_value(key))
        if value == nil then
            return default
        end
        return value
    end,
})

basalt.store = setmetatable({}, {
    __index = function(_, key)
        return read(key, raw.store_get(key))
    end,
    __newindex = function(_, key, value)
        check(raw.store_set(key, encode(value)), key)
    end,
})

function basalt.json(name, value)
    if value == nil then
        return read(name, raw.data_read(name))
    end
    check(raw.data_write(name, encode(value)), name)
end

function basalt.translate(key, args)
    local status, text = raw.translate(key, pack(args))
    check(status, key)
    return text
end

function basalt.permission(subject, node)
    local status = raw.permission_check(subject, node)
    check(status, node)
    return status == 1
end

function core.Player:has_permission(node)
    return check(raw.permission_has(self.handle, node), node) == 1
end

function core.Player:get_data(key, default)
    local status, value = raw.data_get_str(self.handle, key)
    if status == -1 then
        return default
    end
    check(status, key)
    return value
end

function core.Player:set_data(key, value)
    if value == nil then
        check(raw.data_remove(self.handle, key), key)
    else
        check(raw.data_set_str(self.handle, key, tostring(value)), key)
    end
end

function basalt.top(key, limit)
    local status, bytes = raw.store_top(key, limit or 10)
    check(status, key)
    local rows, at = {}, 1
    while at <= #bytes do
        local name, value
        name, value, at = string.unpack("<s4i8", bytes, at)
        rows[#rows + 1] = { name = name, value = value }
    end
    return rows
end
