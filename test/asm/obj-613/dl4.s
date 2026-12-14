# Review 613's F2: line entries in two subsections, the sequence's end at subsection 0's end (MCStreamer::endSection's TODO).
.file 1 "a.c"
.text
.loc 1 1
  addi a0,a0,1
.text 1
.loc 1 2
  call x
.loc 1 3
  ret
.text 0
.loc 1 4
  addi a0,a0,2
.option norelax
.loc 1 5
  beq a0, a1, 1f
  addi a0,a0,2
1:
.loc 1 6
  ret
