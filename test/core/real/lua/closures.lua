-- closures, upvalues shared and per iteration, varargs, recursion, tail calls
local function counter() local n = 0 return function() n = n + 1 return n end end
local c1, c2 = counter(), counter() print(c1(), c1(), c1(), c2())
local fs = {} for i = 1, 5 do fs[i] = function() return i * i end end print(fs[1](), fs[3](), fs[5]())
local function sum(...) local s = 0 for _, v in ipairs({...}) do s = s + v end return s, select("#", ...) end print(sum(1, 2, 3, 4))
local function fib(n) if n < 2 then return n end return fib(n - 1) + fib(n - 2) end print(fib(25))
local function loop(n, acc) if n == 0 then return acc end return loop(n - 1, acc + n) end print(loop(100000, 0))
local a, b = 1, 2 local function swap() a, b = b, a end swap() print(a, b)
print((function(...) return select(2, ...) end)(10, 20, 30))
local memo = setmetatable({}, {__mode = "k"}) print(type(memo), getmetatable(memo).__mode)
