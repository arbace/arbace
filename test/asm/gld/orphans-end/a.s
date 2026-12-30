# A section the script gives only its name to stands at the end of the output's of that name. Our own, for gld-check (EPL-1.0).
.globl _start
.text
_start: nop
.section .early,"ax",@progbits
 .byte 1,2,3
.section .knobs,"aw",@progbits
 .quad ends
