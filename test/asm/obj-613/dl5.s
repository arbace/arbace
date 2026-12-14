# Review 613's F2: three subsections, a negative address advance without relaxation (MC's unsigned AddrDelta).
.file 1 "a.c"
.text
.loc 1 1
  addi a0,a0,1
  call y
  addi a0,a0,1
.text 2
.loc 1 2
  call x
.loc 1 3
  ret
.text 1
  nop
.text 0
.loc 1 4
  addi a0,a0,2
.loc 1 6
  ret
