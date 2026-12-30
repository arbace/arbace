# Sections of one kind, some loaded elsewhere than they run. Our own, for gld-check (EPL-1.0).
.globl _start
.section .one,"ax",@progbits
_start: .byte 1
.section .two,"ax",@progbits
 .byte 2
.section .three,"ax",@progbits
 .byte 3
.section .four,"ax",@progbits
 .byte 4
.section .room,"aw",@nobits
 .skip 7
.section .more,"aw",@nobits
 .skip 9
