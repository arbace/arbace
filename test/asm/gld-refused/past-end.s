# a place to correct that reaches past the end of its section
	.data
	.byte	1
	.reloc	.data + 1, R_X86_64_32, _start
