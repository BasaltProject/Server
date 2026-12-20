local raw, encode, decode, core = ...
local check, read, register = core.check, core.read, core.register

basalt.service = {}

function basalt.service.provide(name, handler)
    local token = register(function(ctx)
        local call = read("service call", raw.value_result(ctx))
        local ok, answer = pcall(handler, call.args, call.caller)
        if not ok then
            error(answer, 0)
        end
        check(raw.service_reply(ctx, encode(answer)), "service reply")
    end)
    local handle = check(raw.service_register(name, token), name)
    return {
        remove = function()
            raw.service_remove(handle)
        end,
    }
end

function basalt.service.has(name)
    return check(raw.service_has(name), name) == 1
end

function basalt.service.list()
    return read("services", raw.service_list())
end

function basalt.service.call(name, args, on_answer, timeout)
    local token = register(function(ctx)
        local result = read("service answer", raw.value_result(ctx))
        on_answer(result.ok, result.ok and result.value or result.error)
    end)
    local status = raw.service_call(name, args == nil and encode(nil) or encode(args), timeout or 0, token)
    if status == -1 then
        on_answer(false, "unavailable")
        return nil
    end
    return check(status, name)
end
