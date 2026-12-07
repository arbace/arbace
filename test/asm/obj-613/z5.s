# Review 613's F3: .option arch, rv64gc gives Zcd: fld and fsd compressed, c.fld accepted.
.option arch, rv64gc
fld fa0, 8(a0)
fsd fa0, 16(a0)
c.fld fa1, 8(a1)
