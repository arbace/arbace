# a third file whose note brings it into the output before the second one's code
.file "c.c"
.section .note.own,"a",@note
n3: .long 4,0,1
.asciz "own"
.text
cc: nop
