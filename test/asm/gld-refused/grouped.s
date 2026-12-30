# the function of once.s in a group of its name
	.section .text.f, "axG", @progbits, f, comdat
	.weak	f
f:	ret
