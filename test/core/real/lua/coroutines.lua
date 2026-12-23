-- coroutines: a generator, values both ways, status, wrap, an error inside one, yield across pcall
local gen = coroutine.wrap(function() for i = 1, 3 do coroutine.yield(i * 10) end return "done" end)
print(gen(), gen(), gen(), gen())
local co = coroutine.create(function(a, b) local c = coroutine.yield(a + b) local d, e = coroutine.yield(c * 2) return d + e end)
print(coroutine.resume(co, 1, 2)) print(coroutine.resume(co, 10)) print(coroutine.resume(co, 3, 4)) print(coroutine.status(co), coroutine.resume(co))
local bad = coroutine.create(function() error("inside") end) print(coroutine.resume(bad))
local p = coroutine.wrap(function() local ok, v = pcall(function() return coroutine.yield(1) + 1 end) coroutine.yield(ok, v) end)
print(p()) print(p(41))
print(coroutine.isyieldable(), select(2, coroutine.running()))
local function producer() return coroutine.create(function() for i = 1, 1000 do coroutine.yield(i) end end) end
local s, pr = 0, producer() while true do local ok, v = coroutine.resume(pr) if not v then break end s = s + v end print(s)
