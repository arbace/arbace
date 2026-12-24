-- Deterministic work a user's script does: lua work.lua DATAFILE TMPFILE. Prints no address, no time and no order of string keys.
local datafile, tmpfile = arg[1], arg[2]
local function section(s) print("== " .. s) end

section "numbers"
print(7 // 2, -7 // 2, 7 // -2, 7.0 // 2, -7 // 2.0, 7 % 3, -7 % 3, 7 % -3, -7.5 % 2, 7.5 % -2)
print(1 / 2, 10 / 2, 3 | 4, 7 & 2, 5 ~ 1, ~0, 1 << 62, 1 << 63, 1 << 64, -1 >> 60, 2 ^ 10, 2 ^ 0.5)
print(math.maxinteger, math.mininteger, math.maxinteger + 1 == math.mininteger, math.maxinteger * 2.0)
print(0.1, 0.1 + 0.2, 1e15, 1e16, 1e100, -0.0, 1 / 0, -1 / 0, 123456789012345678)
print(string.format("%.14g %.17g %.3f %e %g %a", 0.1, 0.1, 2 / 3, 12345.678, 1e-5, 1.0))
print(string.format("%d %5d|%-5d|%05d %x %X %#x %o %c %i", 42, 42, 42, 42, 255, 255, 255, 8, 65, -3))
print(math.type(1), math.type(1.0), math.type("1"), math.tointeger(3.0), math.tointeger(3.5), 1 == 1.0, "10" + 5, "0x10" * 2, "3.0" + 1)
print(math.floor(-3.5), math.ceil(-3.5), math.fmod(-7, 3), math.abs(math.mininteger), math.ult(1, -1), math.max(3, 9.5, 2), math.min(3, 1))
print(string.format("%.10f %.10f %.10f %.10f", math.sin(1), math.exp(1), math.log(10), math.atan(1, 2)), math.sqrt(2), math.log(8, 2))
print(tonumber("  12  "), tonumber("1e1"), tonumber("z", 36), tonumber("8", 8), tonumber("0x.8p1"), tonumber(""), tonumber("1 2"))
do local s = 0; for i = 10, 1, -3 do s = s * 10 + i end; local n = 0; for x = 0, 1, 0.1 do n = n + 1 end; print(s, n) end
do local x = 1; for i = 1, 30 do x = x * i end; print(x); local h = 5381; for i = 1, 100 do h = (h * 33) ~ i end; print(h) end

section "strings"
print(#"hello", ("x"):rep(5, "-"), ("Hello"):upper(), ("Hello"):lower(), ("abc"):reverse(), ("hello"):sub(2, -2), ("hello"):byte(1, -1))
print(("hello world"):find("o w"), ("hello world"):find("o", 6), ("a.b"):find(".", 1, true), ("abc"):find("b", -1), ("x"):find("", 10))
print(("key = value"):match("^(%w+)%s*=%s*(%w+)$"), ("2026-12-23"):match("(%d+)-(%d+)-(%d+)"), ("  trim  "):match("^%s*(.-)%s*$") .. "|")
print(("hello world"):gsub("o", "0"), ("hello"):gsub("", "-"), ("abc"):gsub("%w", "%0%0"), ("$name is $age"):gsub("%$(%w+)", {name = "Ann", age = 7}))
print(("one two three"):gsub("%w+", function(w) if #w == 3 then return w:upper() end end, 2), ("THE (quick) fox"):find("%((%a+)%)"))
print(("f(a(b)c)d"):match("%b()"), ("THE (quick) fox"):gsub("%f[%a]%a+", string.lower), ("a,b,,c"):gsub(",", ";", 2))
for k, v in ("a=1, b=2, c=3"):gmatch("(%w+)=(%w+)") do io.write(k, ":", v, " ") end print()
print(string.format("%q", 'a "quoted"\n\\ \0 string\r'), string.format("%q %q", 1 / 3, math.mininteger), string.format("%-10s|%10s|%.2s", "ab", "cd", "xyz"))
print(string.pack("<i4 >i2 z s1", 100, -2, "zs", "len"):byte(1, -1)) print(string.unpack("<i4 >i2 z s1", string.pack("<i4 >i2 z s1", 100, -2, "zs", "len")))
print("\65\x42\u{48}\z
       C", #"\u{20AC}", utf8.len("h\u{e9}llo"), utf8.codepoint("h\u{e9}", 1, -1), utf8.char(72, 228, 8364, 0x10FFFF), utf8.offset("a\u{e9}b", 3))
print("a" < "b", "a" < "B", "" < "a", "Z" < "a", "10" < "9", "a\0b" < "a\0c", #"a\0b") print(tostring(nil), tostring(true), tostring(-0.0), 1 .. 2)

section "tables"
do
  local t = {5, 2, 8, 1, 9, 3}
  table.sort(t) print(table.concat(t, ",")) table.sort(t, function(a, b) return a > b end) print(table.concat(t, ",", 2, 4))
  table.insert(t, 7) table.insert(t, 1, 0) print(#t, table.remove(t), table.remove(t, 1), table.remove(t, 3), table.concat(t, " "))
  print(table.unpack({1, 2, 3}, 2)) print(select("#", table.unpack({n = 3}, 1, 3)), select(-1, "a", "b"), table.pack(1, nil, 3).n)
  print(table.concat(table.move({1, 2, 3}, 1, 3, 3), ","))
  local words, count, keys = {}, {}, {}
  for w in ("the cat the dog a cat the end"):gmatch("%a+") do words[#words + 1] = w; count[w] = (count[w] or 0) + 1 end
  for k in pairs(count) do keys[#keys + 1] = k end table.sort(keys, function(a, b) if count[a] ~= count[b] then return count[a] > count[b] end return a < b end)
  for _, k in ipairs(keys) do io.write(k, "=", count[k], " ") end print()
  local big, sum = {}, 0 for i = 1, 5000 do big[i * 3] = i end for i = 1, 5000, 2 do big[i * 3] = nil end for _, v in pairs(big) do sum = sum + v end print(sum, next({}), rawlen({1, 2}))
  local n = {} for i = 1, 300 do n[i] = (i * 7919) % 1009 end table.sort(n) local ok = true for i = 2, #n do ok = ok and n[i - 1] <= n[i] end print(ok, n[1], n[150], n[300])
  local f = {[1.0] = "one", [2 ^ 53] = "big"} print(f[1], f[2 ^ 53 | 0])
end

section "closures"
do
  local function counter(n) return function(d) n = n + (d or 1) return n end, function() return n end end
  local inc, get = counter(10) inc() inc(5) print(get()) local fs = {} for i = 1, 3 do fs[i] = function() i = i + 1 return i end end print(fs[1](), fs[1](), fs[2](), fs[3]())
  local function va(...) local a, b = ... return select("#", ...), a, b, ... end print(va()) print((va(1, 2))) print(va(nil, nil))
  local function tail(n, acc) if n == 0 then return acc end return tail(n - 1, acc + n) end print(tail(100000, 0))
  local function compose(...) local f = {...} return function(x) for i = #f, 1, -1 do x = f[i](x) end return x end end print(compose(function(x) return x + 1 end, function(x) return x * 2 end)(5))
  for i = 1, 3 do for j = 1, 3 do if j == 2 then goto continue end io.write(i, j, " ") ::continue:: end end print()
  local x <const> = 5 do local c <close> = setmetatable({}, {__close = function(_, e) print("closed", e) end}) print("inside", x) end
  print(load("return 1 + ...")(41), load("syntax error here"), type(load(function() return nil end))) local env = {y = 3} print(load("y = y * 2 return y", "chunk", "t", env)(), env.y, y)
  local d = string.dump(function(a) return a * 3 end) print(load(d, "d", "b")(14), load(d, "d", "t"))
end

section "coroutines"
do
  local function gen(n) return coroutine.wrap(function() for i = 1, n do coroutine.yield(i, i * i) end return "done" end) end
  local g = gen(3) print(g()) print(g()) print(g()) print(g()) print(pcall(g))
  local co = coroutine.create(function(a, b) local c = coroutine.yield(a + b) local d, e = coroutine.yield(c * 2) error({code = d + e}) end)
  print(coroutine.resume(co, 1, 2)) print(coroutine.resume(co, 10)) local ok, e = coroutine.resume(co, 3, 4) print(ok, type(e), e.code, coroutine.status(co)) print(coroutine.resume(co))
  local function permute(a, n) n = n or #a if n <= 1 then coroutine.yield(table.concat(a)) else for i = 1, n do a[n], a[i] = a[i], a[n] permute(a, n - 1) a[n], a[i] = a[i], a[n] end end end
  for p in coroutine.wrap(function() permute({"a", "b", "c"}) end) do io.write(p, " ") end print() print(coroutine.isyieldable(), select(2, coroutine.running()))
  local c2 = coroutine.create(function() local z <close> = setmetatable({}, {__close = function() print("co closed") end}) coroutine.yield() end) coroutine.resume(c2) print(coroutine.close(c2), coroutine.status(c2))
  print(select(2, pcall(table.sort, {3, 1, 2}, function(a, b) return coroutine.yield() end)))
end

section "metatables"
do
  local V = {} V.__index = V
  V.__add = function(a, b) return V.new(a.x + b.x, a.y + b.y) end V.__eq = function(a, b) return a.x == b.x and a.y == b.y end V.__lt = function(a, b) return a.x < b.x end V.__le = function(a, b) return a.x <= b.x end
  V.__tostring = function(a) return "(" .. a.x .. "," .. a.y .. ")" end V.__len = function() return 2 end V.__call = function(s, k) return s.x * k end V.__concat = function(a, b) return tostring(a) .. "~" .. tostring(b) end V.__unm = function(a) return V.new(-a.x, -a.y) end
  V.__idiv = function() return "idiv" end V.__band = function() return "band" end V.__shl = function() return "shl" end V.__name = "Vec"
  function V.new(x, y) return setmetatable({x = x, y = y}, V) end function V:norm() return self.x ^ 2 + self.y ^ 2 end
  local a, b = V.new(1, 2), V.new(3, 4) print(tostring(a + b), a == V.new(1, 2), a < b, a >= b, #a, a(10), a .. b, a .. "s", tostring(-a), b:norm(), a // 1, a & 1, a << 1)
  local log = {} local p = setmetatable({}, {__index = function(_, k) log[#log + 1] = "get " .. k return k .. "!" end, __newindex = function(t, k, v) log[#log + 1] = "set " .. k rawset(t, k, v) end})
  p.a = 1 print(p.a, p.b, rawget(p, "b")) p.a = 2 print(table.concat(log, ";")) print(getmetatable("").__index == string, getmetatable(setmetatable({}, {__metatable = "locked"})))
  local A = {} A.__index = A function A:hi() return "A" .. self.n end local B = setmetatable({}, {__index = A}) B.__index = B function B:hi() return "B" .. A.hi(self) end print(setmetatable({n = 1}, B):hi())
  for k, v in setmetatable({}, {__pairs = function() return function(_, k) if not k then return 1, "one" end end, nil, nil end}).__pairs or pairs(setmetatable({}, {__pairs = function() return function(_, k) if not k then return 1, "one" end end, nil, nil end})) do print(k, v) end
end

section "gc"
do
  local n, weak = 0, setmetatable({}, {__mode = "k"}) for i = 1, 200 do setmetatable({}, {__gc = function() n = n + 1 end}) weak[{}] = i end
  collectgarbage() collectgarbage() local left = 0 for _ in pairs(weak) do left = left + 1 end print(n, left, collectgarbage("count") > 0, collectgarbage("isrunning"))
  collectgarbage("generational") local t = {} for i = 1, 20000 do t[i % 100 + 1] = {i, tostring(i)} end collectgarbage("incremental") local s = 0 for _, v in ipairs(t) do s = s + v[1] + #v[2] end print(s)
  local order = {} for i = 1, 3 do setmetatable({}, {__gc = function() order[#order + 1] = i end}) end collectgarbage() print(table.concat(order, ","))
end

section "errors"
print(pcall(error, "msg")) print(pcall(error, "msg", 0)) print(pcall(error)) print(pcall(error, {1})== false) print(pcall(function() error("here") end)) print(pcall(function() error("up", 2) end))
print(pcall(function() local t = nil; t.x = 1 end)) print(pcall(function() return 1 + {} end)) print(pcall(function() return #5 end)) print(pcall(function() return {} < {} end)) print(pcall(function() return 1 < "2" end))
print(pcall(function() return 1 // 0 end)) print(pcall(function() return 1 % 0 end)) print(1 // 0.0, 1 % math.huge) print(pcall(function() return 2 ^ 53 | 0.5 end)) print(pcall(function() return "a" | 1 end))
print(pcall(string.rep)) print(pcall(string.rep, "x", -1)) print(pcall(setmetatable, 1, 2)) print(pcall(("x").bad)) print(pcall(string.format, "%d", 1.5)) print(pcall(string.format, "%y", 1))
print(xpcall(function() error("E") end, function(m) return "handled " .. m end)) print(select("#", xpcall(function(...) return ... end, print, 1, 2, 3)))
do local function deep(n) return 1 + deep(n + 1) end local ok, e = pcall(deep, 1) print(ok, e:match("stack overflow")) end print(pcall(string.find, "a", "[a")) print(pcall(string.gsub, "a", "(", "")) print(pcall(assert, false)) print(pcall(assert, nil, "why"))
do local ok, tb = xpcall(function() local x = nil; x() end, debug.traceback) print(ok, (tb:gsub("%[C%].*", "[C]"))) end

section "files"
do
  local n = 0 for l in io.lines(datafile) do n = n + 1 print(n, #l, l) end local f = assert(io.open(datafile)) print(f:read("l")) print(f:read(4), f:read("n"), f:read("L")) print(f:seek("cur"), f:seek("set", 0), f:seek("end"))
  f:seek("set", 31) print(f:read("n", "n", "n")) print(#f:read("a"), f:read("a"), f:read("l"), f:read(0)) f:close() print(pcall(f.read, f), io.type(f), io.type(io.stdout), io.type(3))
  local o = assert(io.open(tmpfile, "w")) o:write("line ", 1, "\n", 2.5, "\n") o:setvbuf("full", 64) for i = 1, 100 do o:write(i, " ") end o:close() local r = io.open(tmpfile, "a+b") r:write("end\0x") r:seek("set") local all = r:read("a") r:close() print(#all, all:sub(1, 20), all:byte(-2, -1))
  print(io.open("/nonexistent/file")) print(os.remove(tmpfile), os.remove(tmpfile) == nil) print(os.time({year = 2026, month = 12, day = 23, hour = 12, isdst = false}) - os.time({year = 2026, month = 12, day = 22, hour = 12, isdst = false}), os.date("!%Y-%m-%d %H:%M:%S", 86400 * 365)) print(os.getenv("NO_SUCH_VARIABLE"))
end
io.stderr:write("to stderr\n") os.exit(7, true)
