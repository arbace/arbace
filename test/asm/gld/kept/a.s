# KEEP of sections with nothing in them: the output section stands, moves the counter as its alignment asks, and has the names in it. Our own, for gld-check (EPL-1.0).
	.globl _start
	.text
_start:	ret
	.section .void,"aw"
	.balign 16
	.section .void2,"aw"
	.section .void3,"a"
	.data
	.byte 1
	.bss
	.skip 5
	.section .void5,"aw"
	.section .aside,"",@progbits
	.byte 2
