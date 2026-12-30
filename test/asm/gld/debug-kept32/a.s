# Debugging information that is written, some of its fields to be filled. Our own, for gld-check (EPL-1.0).
.globl _start
.text
 nop
_start: nop
.section .debug_info,"",@progbits
 .p2align 2
 .byte 1
 .long _start + 2
 .asciz "a text, a text, a text, a text, a text, a text, a text"
 .long .debug_info + 5
