# Review 613's F2: a line table across a linker-relaxable call (relaxDwarfLineAddr: DW_LNS_fixed_advance_pc, ADD16/SUB16).
.file 1 "a.c"
.text
.globl _start
_start:
.loc 1 1
  addi a0, a0, 1
.loc 1 2
  call foo
.loc 1 3
  ret
.loc 1 5
foo:
  ret
