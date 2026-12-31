# Our own, for gld-check.
	.text
three:	ret
	.section .init_array.200,"aw",@init_array
	.quad three
	.section .init_array,"aw",@init_array
	.quad three
	.section .init_array.00101,"aw",@init_array
	.quad three
	.section .fini_array.101,"aw",@fini_array
	.quad three
	.section .fini_array,"aw",@fini_array
	.quad three
