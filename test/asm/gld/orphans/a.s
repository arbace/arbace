# Sections the script names nowhere, of every kind: ld finds each a place behind the section of its kind. Our own, for gld-check (EPL-1.0).
.globl _start
.text
_start: nop
 nop
 nop
.section .early,"ax",@progbits
 .byte 1,2,3
 .long knob - .
.section .rodata,"a",@progbits
 .byte 4
.section .names,"a",@progbits
 .byte 5,6,7,8,9
.section .names2,"a",@progbits
 .p2align 2
 .long _start
.data
 .byte 1
.section .knobs,"aw",@progbits
.globl knob
knob: .byte 2
.section .bss,"aw",@nobits
 .skip 3
.section .late,"aw",@nobits
 .skip 5
.section .early2,"ax",@progbits
 .p2align 3
 .byte 9
.section .other,"ax",@progbits
 .byte 7
.section .remark,"a",@note
 .long 4, 0, 1
 .asciz "our"
