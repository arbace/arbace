// When a gap between two sections begins a segment: one that leaves out a whole page of the largest, 64 KiB, not one that reaches into the next.
	.text
	nop
	.section .near, "aw"
	.skip	24, 1
	.section .wide, "aw"
	.skip	16, 2
	.section .far, "aw"
	.skip	16, 3
	.section .code, "ax"
	nop
