# Review 613's F5: a .fill of a constant count folds, a .balign does not.
.text
f:
.cfi_startproc
  addi sp, sp, -16
.cfi_def_cfa_offset 16
  .fill 3, 4, 0x13
.cfi_def_cfa_offset 24
  .balign 8
  addi a0,a0,1
.cfi_def_cfa_offset 32
  ret
.cfi_endproc
.globl h
h:
  call g
g: ret
