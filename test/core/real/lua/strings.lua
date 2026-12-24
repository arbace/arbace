-- strings and patterns (CRS23 mach-real-arm64): every line is printed by both runs, the processor's and the evaluator's
local s = "The quick brown fox jumps over the lazy dog"
print(#s, s:upper(), s:lower():sub(5, 9), s:rep(2, "|"):len())
print(s:find("fox"), s:find("o", 15, true), s:match("(%a+) dog$"))
for w in s:gmatch("%a+") do io.write(w:reverse(), " ") end print()
print((s:gsub("%w+", function(w) return #w end)))
print(string.format("%q", "a\0b\n\"c\"\t\200"), ("x"):byte(), string.char(72, 105))
print(("%5s|%-5s|%05d|%x|%X|%o|%c|%%"):format("ab", "cd", 42, 255, 255, 8, 65))
print(("key=val; k2=v2"):gsub("(%w+)=(%w+)", "%2=%1"))
print(string.format("%-10.3s|", "abcdef"), ("abc"):rep(0), ("[%s]"):format(("  trim  "):match("^%s*(.-)%s*$")))
local t = {} for k, v in string.gmatch("a=1, b=2, c=3", "(%w+)=(%w+)") do t[#t + 1] = k .. v end print(table.concat(t, ","))
print(utf8.char(72, 228, 8364, 128512), utf8.len("häll€"), #utf8.char(128512))
print(("%d items"):format(3), tostring(nil), tostring(true), ("abc"):find("b", 1, true))
