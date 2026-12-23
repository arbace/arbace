-- tables: the array part, sort with a comparator, concat, remove and insert, the length, keys sorted before they are printed
local t = {}
for i = 1, 100 do t[i] = (i * 37) % 101 end
table.sort(t) print(t[1], t[50], t[100], #t)
table.sort(t, function(a, b) return a > b end) print(table.concat(t, " ", 1, 10))
table.insert(t, 1, -1) table.insert(t, 999) print(#t, t[1], t[#t], table.remove(t), table.remove(t, 1), #t)
local h = {} for i = 1, 50 do h["k" .. i] = i * i end h.k7 = nil
local ks = {} for k in pairs(h) do ks[#ks + 1] = k end table.sort(ks) print(#ks, ks[1], ks[#ks], h.k49)
print(table.unpack({1, 2, 3}), select("#", table.unpack({1, nil, 3}, 1, 3)), select(-1, 1, 2, 3))
local m = table.move({1, 2, 3, 4, 5}, 2, 4, 1) print(table.concat(m, ","))
local n = setmetatable({}, {__index = function(_, k) return k * 2 end}) print(n[21], rawget(n, 21))
print(next({}), type(next({a = 1})), #"" , rawlen({1, 2}), rawequal(t, t))
