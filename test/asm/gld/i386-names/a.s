# A compiler's own names for its strings, and a name nobody defines, where the relocations are kept. Our own, for gld-check (EPL-1.0).
.globl _start
.weak nobody
.text
_start: .long .LC1, near, .LC0 + 1, nobody
near: nop
.section .rodata.str1.1,"aMS",@progbits,1
.LC0: .asciz "one"
.LC1: .asciz "two"
.LC2: .asciz "nobody asks"
kept: .asciz "one"
