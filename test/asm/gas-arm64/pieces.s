// gas: --gdwarf-5
// A place within a merged piece, a number away from its name: the linker joins equal pieces, so the relocation says the name, in instructions
// as in data; the name alone is its section and place. Arbace's own, EPL-1.0.
	.text
greet:	adrp x0, .Lhello
	add x0, x0, :lo12:.Lhello
	adrp x1, .Lhello + 2
	add x1, x1, :lo12:.Lhello + 2
	ldrb w2, [x1, :lo12:.Lhello + 2]
	ldrh w3, [x1, :lo12:.Lpair + 2]
	ldr w4, [x1, :lo12:.Lpair + 4]
	ldr x5, [x1, :lo12:.Lpair + 8]
	ldr q6, [x1, :lo12:.Lpair + 16]
	adr x7, .Lbye + 1
	ldr x8, .Lpair + 8
	ldr x8, .Lpair
	movz x9, #:abs_g1:.Lbye + 3
	movk x9, #:abs_g0_nc:.Lbye + 3
	b .Lcode + 4
	bl .Lcode + 8
	cbz x9, .Lcode + 4
	tbnz x9, #3, .Lcode + 8
	b.eq .Lcode + 4
	b .Lcode
	adrp x10, .Lplain + 1
	add x10, x10, :lo12:.Lplain - 1
	adrp x11, .Lhello - 1
	ret
	.section .greet, "aMS", @progbits, 1
.Lhello:	.asciz "hello"
.Lbye:	.asciz "good bye"
	.section .pairs, "aM", @progbits, 8
	.xword 1
.Lpair:	.xword 2, 3, 4
	.section .ways, "axM", @progbits, 4
	nop
.Lcode:	nop
	nop
	nop
	.section .plain, "a", @progbits
	.byte 0
.Lplain:	.byte 1, 2
	.data
	.xword .Lbye + 1, .Lbye, .Lplain + 1
	.word .Lbye - . + 1
