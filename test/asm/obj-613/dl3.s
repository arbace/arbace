# Review 613's F2: an advance above 60,000 bytes across a call (DW_LNE_set_address over ADD64/SUB64), a section's end after an alignment.
.file 1 "a.c"
.text
.globl _start
_start:
.loc 1 1
  call foo
  .zero 70000
.loc 1 2
  ret
.loc 1 3
  call foo
foo:
  ret
.section .text.b,"ax"
.loc 1 7
  addi a0,a0,1
  .p2align 3
.loc 1 8
  ret
.loc 1 9
  .p2align 4
