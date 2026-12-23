-- files: a file written, read back by lines and whole, appended, seeked; os.remove; then os.exit with a status
local name = "lua-files.tmp"
local f = assert(io.open(name, "w")) for i = 1, 100 do f:write(i, " ", i * i, "\n") end f:close()
local n, s = 0, 0 for l in io.lines(name) do local a, b = l:match("(%d+) (%d+)") n = n + 1 s = s + tonumber(b) end print(n, s)
local g = assert(io.open(name, "a")) g:write("end\n") g:close()
local h = assert(io.open(name, "r")) local all = h:read("a") print(#all, all:sub(-4)) h:seek("set", 0) print(h:read("l"), h:read("n"), h:seek("cur")) h:close()
print(io.open("no-such-file.tmp"))
print(os.remove(name), io.open(name))
io.write("bye\n") io.stdout:flush()
os.exit(3)
