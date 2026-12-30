// By what a relocation names its place: a local one by its section, but one in a section of merged pieces by distance, or with something added. Arbace's own, EPL-1.0.
	adr x0, text
	adrp x0, text
	add x0, x0, :lo12:text + 1
	ldr x1, piece
	adrp x1, piece
	add x1, x1, :lo12:piece
	adrp x2, :got:there
	ldr x2, [x2, :got_lo12:there]
	adrp x2, :got:data
	ldr x2, [x2, :got_lo12:data]
	adrp x3, :gottprel:thread
	add x3, x3, :tprel_lo12_nc:thread
	movz x4, #:abs_g0:data
	b data
	bl shown
	cbz x0, shown
	tbz x0, #1, shown
	b.eq shown
	adr x0, shown
text:	nop
	.globl shown
shown:	nop
	.weak maybe
maybe:	b maybe
	.data
data:	.quad text, text + 4, shown, piece, piece + 1
	.long piece - ., text - ., shown - .
	.long 5f - .
	.section .pieces,"aMS",@progbits,1
	.asciz "one"
piece:	.asciz "two"
5:	.asciz "three"
	.section .tdata,"awT",@progbits
thread:	.quad 1
	.quad .named
	.section .named,"a",@progbits
