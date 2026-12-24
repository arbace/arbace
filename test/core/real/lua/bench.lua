-- lua bench.lua SCALE: the same work at every SCALE's size; prints results only
local k = tonumber(arg[1]) or 1
local function fib(n) if n < 2 then return n end return fib(n - 1) + fib(n - 2) end
print("fib", fib(20 + k))
do local n, c, s = 20000 * k, 0, {} for i = 2, n do s[i] = true end for i = 2, n do if s[i] then c = c + 1 for j = i * i, n, i do s[j] = false end end end print("sieve", c) end
do local x, y = 0.0, 0.0 for i = 1, 50000 * k do x = x + 1.0 / (i * i) y = y * 0.5 + x end print("floats", string.format("%.12f %.12f", x, y)) end
do local r, t = 42, {} for i = 1, 5000 * k do r = (r * 1103515245 + 12345) % 2147483648 t[i] = r end table.sort(t) print("sort", t[1], t[#t // 2], t[#t]) end
do local b = {} for i = 1, 4000 * k do b[#b + 1] = ("%d:%s"):format(i, ("x"):rep(i % 7)) end local s = table.concat(b, ",") local n = 0 for w in s:gmatch("x+") do n = n + #w end print("strings", #s, n, select(2, s:gsub("%d+", ""))) end
do local function tree(d) if d == 0 then return {} end return {tree(d - 1), tree(d - 1)} end local function cnt(t) if not t[1] then return 1 end return 1 + cnt(t[1]) + cnt(t[2]) end local n = 0 for i = 1, 4 * k do n = n + cnt(tree(9)) end print("trees", n) end
