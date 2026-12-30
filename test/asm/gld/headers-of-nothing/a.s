# Numbers of what has no bytes: a program header without a section, the place in the file of empty sections, a name before the first one in memory. Our own, for gld-check (EPL-1.0).
	.globl _start
	.text
_start:	ret
	.data
	.byte 1, 2, 3
