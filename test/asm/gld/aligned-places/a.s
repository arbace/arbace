# ALIGN(PLACE, N) in a section aligns the place by its offset in its own section; ALIGN(N), and outside the sections, by its address
	.globl _start, there
	.text
_start:	ret
	.skip 9
there:	ret
	.data
	.byte 1, 2, 3
