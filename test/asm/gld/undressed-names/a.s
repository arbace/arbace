# Which sections -S takes for debugging information by their names, and which it keeps. Our own, for gld-check (EPL-1.0).
	.globl _start
	.text
_start:	ret
	.section .zdebug_like,"",@progbits
	.byte 1, 2
	.section .debug_like,"",@progbits
	.byte 3
	.section .gdb_index,"",@progbits
	.byte 4, 5, 6
	.section .line,"",@progbits
	.byte 7
	.section .stab,"",@progbits
	.byte 8
	.section .lined,"",@progbits
	.byte 9
	.section .kept,"",@progbits
	.byte 10
