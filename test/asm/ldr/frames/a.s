# frames: this file's end between two words, the next one's begin at a doubleword; the last one of all loses its padding
.file "a.c"
.text
.globl fa
fa: .cfi_startproc
 push %rbx
 .cfi_adjust_cfa_offset 8
 .cfi_rel_offset %rbx, 0
 pop %rbx
 .cfi_adjust_cfa_offset -8
 ret
 .cfi_endproc
