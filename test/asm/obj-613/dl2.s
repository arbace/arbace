# Review 613's F2: line advances across a call and an R_RISCV_ALIGN alignment, a .fill's line entry at the next .loc.
.file 1 "a.c"
.text
.globl _start
_start:
.loc 1 1
  addi a0, a0, 1
.loc 1 2
  addi a0, a0, 2
.loc 1 3
  call foo
.loc 1 4
  addi a0, a0, 3
  .p2align 4
.loc 1 9
  ret
.loc 1 8
foo:
  .fill 70000, 1, 0
.loc 1 12
  ret
