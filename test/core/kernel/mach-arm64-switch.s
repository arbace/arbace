# arm64 on the flat dialect (doc/core/SPEC.md §47.5, the twin of mach-amd64-switch): a compiler's switches in code for any address, as gcc
# writes them for arm64: the table by adrp and add, an entry loaded by the index (a byte by ldrb, a half by ldrh, a word by ldrsw), adr of
# the base, the case the base and the entry times 4, br. A linked file keeps no names of the cases; the half table leads to a case before
# its base (-2). The tables lie one after another, so a table read past its compare's bound reads the next one's entries.
# Byte: 1 + 4 + 2 + 1; half: 64 + 16 + 32; word: -3 + 128; 245 in all
# exit: 245
# judge: cpu
	.text
	.globl	_start
	.type	_start,@function
_start:	mov	w19, #0
	mov	w20, #0
1:	cmp	w20, #3
	b.hi	2f
	adrp	x1, tb
	add	x1, x1, :lo12:tb
	ldrb	w1, [x1, w20, uxtw]
	adr	x2, .Lb0
	add	x1, x2, w1, sxtb #2
	br	x1
.Lb0:	add	w19, w19, #1
	b	9f
.Lb1:	add	w19, w19, #2
	b	9f
.Lb2:	add	w19, w19, #4
	b	9f
9:	add	w20, w20, #1
	b	1b
2:	mov	w20, #0
3:	cmp	w20, #2
	b.hi	4f
	adrp	x1, th
	add	x1, x1, :lo12:th
	ldrh	w1, [x1, w20, uxtw #1]
	adr	x2, .Lh0
	add	x1, x2, w1, sxth #2
	br	x1
.Lhm:	add	w19, w19, #16
	b	8f
.Lh0:	add	w19, w19, #32
	b	8f
.Lh1:	add	w19, w19, #64
8:	add	w20, w20, #1
	b	3b
4:	mov	w20, #0
5:	cmp	w20, #1
	b.hi	6f
	adrp	x1, tw
	add	x1, x1, :lo12:tw
	ldrsw	x1, [x1, w20, uxtw #2]
	adr	x2, .Lw0
	add	x1, x2, x1, lsl #2
	br	x1
.Lw0:	add	w19, w19, #128
	b	7f
.Lw1:	sub	w19, w19, #3
7:	add	w20, w20, #1
	b	5b
6:	mov	w0, w19
	mov	x8, #93
	svc	#0
	.section .rodata
# the entries in words from the base: .Lb0 0, .Lb1 2, .Lb2 4; .Lhm -2, .Lh0 0, .Lh1 2; .Lw0 0, .Lw1 2
tb:	.byte	0, 4, 2, 0
th:	.hword	2, -2, 0
	.p2align 2
tw:	.word	2, 0
