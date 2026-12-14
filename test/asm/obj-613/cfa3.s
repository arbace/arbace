# Review 613's F5: a frame advance across a branch under .option norelax (an FT_Relaxable fragment).
.text
f:
.cfi_startproc
  addi sp, sp, -16
.cfi_def_cfa_offset 16
.option push
.option norelax
  beq a0, a1, 1f
  addi a0, a0, 1
1:
.option pop
.cfi_def_cfa_offset 32
  call g
  ret
.cfi_endproc
g: ret
