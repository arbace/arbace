# An INFO section with inputs that are loaded, and sections whose bytes the script alone gives: what stands behind, and the flags. Our own, for gld-check (EPL-1.0).
	.globl _start
	.text
_start:	ret
	.section .told,"a"
	.byte 1, 2, 3, 4
	.section .told2,"aw",@nobits
	.skip 5
	.section .behind,"a"
	.byte 5
	.section .behind2,"aw"
	.byte 6
