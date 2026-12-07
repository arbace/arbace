# Review 613's L1: .option arch, rv64imac in subsection 1 before a call; an alignment in subsection 0 after six more fragments (MC's copySTI count: R_RISCV_ALIGN).
.text 1
.option arch, rv64imac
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
