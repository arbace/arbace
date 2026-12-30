// Where does the symbol of the section stand that .ident makes? And what are uxtw and wrffr? Arbace's own, EPL-1.0.
	.text
	.ident "own"
start:	uxtw	x3, w9
	uxtw	w4, w10
	uxtw	xzr, w1
	uxth	w5, w11
	sxtw	x6, w12
	.arch_extension sve
	rdffr	p3.b
	wrffr	p3.b
	.section .later, "a"
	.word 1
	.cfi_sections .debug_frame
	.text
	.cfi_startproc
	nop
	.cfi_endproc
	.section .pieces, "aMS", @progbits, 1
1:	.string "one"
1:	.string "two"
	.section .later, "a"
	.xword 1b
	.word 1b - .
