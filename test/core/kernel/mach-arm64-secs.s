# asm-large-1225 (doc/core/SPEC.md §46.10): 10,000 sections of their own (orphans: the linker keeps each by its name), a byte of 1 in each, read through a
# table of their addresses: 10,000
# exit: 0
	.text
	.globl	_start
	.macro sec
	.pushsection .s\@,"aw",@progbits
b\@:	.byte	1
	.popsection
	.pushsection dptrs,"aw",@progbits
	.quad	b\@
	.popsection
	.endm
_start:	adrp	x19, __start_dptrs
	add	x19, x19, :lo12:__start_dptrs
	adrp	x20, __stop_dptrs
	add	x20, x20, :lo12:__stop_dptrs
	mov	x0, #0
1:	cmp	x19, x20
	b.eq	2f
	ldr	x9, [x19], #8
	ldrb	w9, [x9]
	add	x0, x0, x9
	b	1b
2:	mov	x9, #10000
	cmp	x0, x9
	cset	x0, ne
	mov	x8, #93
	svc	#0
	.rept	10000
	sec
	.endr
