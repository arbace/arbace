// Which names does ar put into its table for an AArch64 object? Two objects; the answer is in gld_arm64_check.ae. Arbace's own, EPL-1.0.
	.globl	one, late
	.weak	two, away
	.comm	room, 16, 8
one:	nop
own:	nop
two:	bl	away
	.data
late:	.xword	own
