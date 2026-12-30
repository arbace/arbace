# asks for the size of a section by the name ld gives it
	.weak	.sizeof..data
	.data
	.quad	.sizeof..data
