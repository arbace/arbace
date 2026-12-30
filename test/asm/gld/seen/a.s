# What two files say of who may see a name, in either order, and what the link leaves out or lays apart: a section marked to be left out, and unloaded ones with an alignment. Our own, for gld-check (EPL-1.0).
	.globl _start
	.text
_start:	ret
	.hidden shy_then_kept, both_shy
	.protected kept_then_shy, kept_then_open
	.internal inner_then_shy
	.data
	.quad shy_then_kept, kept_then_shy, kept_then_open, open_then_kept, inner_then_shy, both_shy
	.section .drop,"e",@progbits
	.quad 0x1122334455667788
	.section .aside,"",@progbits
	.byte 1
	.section .aside2,"",@progbits
	.balign 16
	.byte 2, 3
	.section .aside3,"",@progbits
	.balign 64
	.byte 4
