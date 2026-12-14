# Review 613's F2 and F5: line advances across an alignment and an MC-relaxable branch under .option norelax.
.file 1 "a.c"
.text
f:
.loc 1 1
  addi sp, sp, -16
.loc 1 2
  .p2align 4
  addi a0, a0, 1
.option push
.option norelax
.loc 1 3
  beq a0, a1, 1f
  addi a0, a0, 1
1:
.option pop
.loc 1 4
  call g
  ret
g: ret
