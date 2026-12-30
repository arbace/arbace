# In which order the objects' own names stand: the first object's first section has no contents in the file. Our own, for gld-check (EPL-1.0).
	.globl _start
	.bss
a_zeros: .skip 4
	.section .empty,"a"
a_empty:
	.section .last,"aw"
_start:
a_last:	.byte 1
