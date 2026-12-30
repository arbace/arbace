// Which names and sections go with the debugging information (-S): its own names, marks and those only it asks for; one that is loaded; what isn't debugging.
	.text
	.weak	asked, unasked
first:	nop
	.section .debug_info, "", %progbits
inside:	.xword	first, unasked
	.globl	outside
outside: .word	1
	.section .debug_loaded, "a", %progbits
here:	.word	2
	.section .stab, "", %progbits
	.xword	first
	.section .line, "", %progbits
	.byte	3
	.section .debug, "", %progbits
	.byte	4
	.section .gdb_index, "", %progbits
	.byte	5
	.section .told, "", %progbits
	.xword	first
	.data
	.balign	8
	.xword	asked, first
