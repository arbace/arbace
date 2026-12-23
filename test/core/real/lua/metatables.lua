-- metatables: arithmetic, comparison, concat, call, index and newindex, tostring, len, close
local V = {} V.__index = V
local function vec(x, y) return setmetatable({x = x, y = y}, V) end
V.__add = function(a, b) return vec(a.x + b.x, a.y + b.y) end
V.__eq = function(a, b) return a.x == b.x and a.y == b.y end
V.__lt = function(a, b) return a.x < b.x end
V.__le = function(a, b) return a.x <= b.x end
V.__tostring = function(a) return "(" .. a.x .. "," .. a.y .. ")" end
V.__concat = function(a, b) return tostring(a) .. tostring(b) end
V.__len = function(a) return a.x + a.y end
V.__call = function(a, k) return a[k] end
V.__unm = function(a) return vec(-a.x, -a.y) end
local p, q = vec(1, 2), vec(3, 4)
print(tostring(p + q), p == vec(1, 2), p < q, q <= p, p .. q, #q, q("y"), tostring(-p))
local log = {} local proxy = setmetatable({}, {__newindex = function(t, k, v) log[#log + 1] = k rawset(t, k, v) end})
proxy.a = 1 proxy.b = 2 proxy.a = 3 print(table.concat(log, ","), proxy.a)
do local x <close> = setmetatable({}, {__close = function() print("closed") end}) print("in") end
print(getmetatable("abc").__index == string, ("x"):rep(3))
local ro = setmetatable({}, {__index = {k = 1}, __newindex = function() error("read-only", 2) end})
print(ro.k, pcall(function() ro.z = 1 end))
