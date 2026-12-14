# Review 613's L1: .attribute arch, "rv64imac" in subsection 1.
.text 1
.attribute arch, "rv64imac"
call f
.text 0
addi a0,a0,1
.p2align 1
addi a0,a0,1
.p2align 1
addi a0,a0,1
.p2align 1
addi a0,a0,1
.p2align 1
addi a0,a0,1
.p2align 1
addi a0,a0,1
.p2align 1
addi a0,a0,1
.p2align 3
nop
f: ret
