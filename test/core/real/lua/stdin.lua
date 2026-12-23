-- read from standard input when given as a script by "-": lines counted and summed
local n, s = 0, 0
for l in io.lines() do n = n + 1 s = s + #l end
print("lines", n, "chars", s)
