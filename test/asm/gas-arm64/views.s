// Which rows whose view must be 0 are written by their address again, which by an advance? Arbace's own, EPL-1.0.
	.file 1 "own.c"
	.text
	.loc 1 1 1 view -0
	.loc 1 2 1 view -0
	nop
	.loc 1 4 1 view -0
	.p2align 5
	.loc 1 6 1 view -0
	nop
	.p2align 5
	.loc 1 9 1 view -0
	.p2align 3
	nop
	.skip 8
	.loc 1 13 1 view -0
	.skip 8
	nop
	.loc 1 16 1 view -0
	.word 1
	.loc 1 18 1
	.org .+8
	.loc 1 20 1 view -0
	nop
// and a .loc before another section
	.loc 1 25 1
	.pushsection .other, "a"
	.word 1
	.popsection
	nop
