# asm-indirect-1225 (doc/core/SPEC.md §47.5; d9bb5fb655's row B, jt-a): a table of words relative to the table, clang's shape, reached by
# adrp and add, whose cases are plain labels (symbols of the symbol table, not the assembler's .L): in text that no function's symbol covers
# each might be a function's start, but the table read makes them the switch's cases. pick(0) gives 11, pick(1) 22
# exit: 33
# judge: cpu
	.text
	.globl	_start
_start:
	mov	x0, #0
	bl	pick
	mov	x19, x0
	mov	x0, #1
	bl	pick
	add	x0, x0, x19
	mov	x8, #93
	svc	#0
pick:
	adrp	x2, tab
	add	x2, x2, :lo12:tab
	ldrsw	x4, [x2, w0, uxtw #2]
	add	x4, x2, x4
	br	x4
c0:	mov	x0, #11
	ret
c1:	mov	x0, #22
	ret
	.section .rodata
	.p2align 2
tab:	.word	c0 - tab, c1 - tab
