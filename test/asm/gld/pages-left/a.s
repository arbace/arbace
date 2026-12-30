# when a gap between two sections begins a segment: one that leaves out a whole page, not one that reaches into the next
	.text
	.globl	_start
_start:	ret
	.section .near, "aw"
	.skip	24, 1
	.section .wide, "aw"
	.skip	16, 2
	.section .less, "aw"
	.skip	16, 3
	.section .whole, "aw"
	.skip	16, 4
	.section .far, "aw"
	.skip	16, 5
