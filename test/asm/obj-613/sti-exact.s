# Review 613's L1: .option exact and noexact (two copySTI each) in subsection 1; an alignment in subsection 0 after three more fragments.
.text 1
.option exact
.option noexact
call f
.text 0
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
