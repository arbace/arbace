// What does KEEP of an input with nothing in it leave: the output section, its place in the file, the counter moved by its alignment?
	.text
	nop
	.section .hollow, "aw"
	.balign	32
	.section .loose, "aw"
	.balign	32
	.section .last, "ax"
	.balign	64
	.data
	.byte	1, 2, 3
