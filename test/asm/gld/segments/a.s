# the program headers ld makes when the script gives none: where one ends and the next begins
	.macro one name, flags, type=@progbits, size=0x10
	.section \name,"\flags",\type
	.zero \size
	.endm
	.section .c0,"ax",@progbits
	.globl _start
_start:	ret
	one .r0, a
	one .w0, aw
	one .b0, aw, @nobits
	one .w1, aw
	one .b1, aw, @nobits
	one .w2, aw
	one .r1, a
	one .n1, a, @note
	one .n2, a, @note
	one .r2, a
	one .n3, a, @note
	.balign 8
	one .n4, a, @note
	one .c1, ax
	one .c2, ax
	one .r3, a
	one .w3, aw
	one .w4, aw
	one .r4, a
	one .c3, ax
	one .r5, a
	one .b2, aw, @nobits
	one .b3, aw, @nobits
	one .c4, ax
	one .r6, a
	one .c5, ax
	one .r7, a
	one .r8, a
