# Review 613's F3: .attribute arch, "rv64gc" on either XLEN.
.attribute arch, "rv64gc"
flw fa0, 8(a0)
fld fa0, 8(a0)
