# arm64 on the flat dialect (doc/core/SPEC.md §47.5; CRS23 arm64-diff, the switches of clang's -O0 that the random programs met): the table
# by one adr (lld relaxes adrp and add to nop and adr), its index kept in memory, compared by a subs into another register before b.hi and
# loaded again, a word loaded by ldrsw, the base an adr of itself, the case the base and the entry in bytes (`add x8, x8, x9`), br.
# Entries: index 0 the third case (+4), 1 and 2 the first (+1): 6
# exit: 6
# judge: cpu
	.text
	.globl	_start
	.type	_start,@function
_start:	sub	sp, sp, #16
	mov	w19, #0
	mov	x20, #0
1:	str	x20, [sp, #8]
	subs	x8, x20, #2
	b.hi	2f
	ldr	x11, [sp, #8]
	nop
	adr	x10, tc
.Lbase:	adr	x8, .Lbase
	ldrsw	x9, [x10, x11, lsl #2]
	add	x8, x8, x9
	br	x8
.Lc0:	add	w19, w19, #1
	b	9f
.Lc1:	add	w19, w19, #2
	b	9f
.Lc2:	add	w19, w19, #4
9:	add	x20, x20, #1
	b	1b
2:	mov	w0, w19
	mov	x8, #93
	svc	#0
	.section .rodata
	.p2align 2
# the entries in bytes from .Lbase: .Lc0 16, .Lc1 24, .Lc2 32
tc:	.word	32, 16, 16
