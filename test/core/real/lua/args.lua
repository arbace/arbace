-- the command line: arg, its negative indices, and the script's varargs
print(#arg, arg[0], arg[1], arg[2], arg[-1] ~= nil, select("#", ...), ...)
