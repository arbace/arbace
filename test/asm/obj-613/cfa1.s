# Review 613's F5: a frame advance across a .p2align before the first call (MC keeps SET6/SUB6: no final layout yet).
.text
f:
.cfi_startproc
  addi sp, sp, -16
.cfi_def_cfa_offset 16
  addi a0, a0, 1
  .p2align 4
  addi a0, a0, 1
.cfi_def_cfa_offset 32
  call g
  ret
.cfi_endproc
g: ret
