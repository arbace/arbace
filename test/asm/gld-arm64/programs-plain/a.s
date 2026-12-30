// And without a version, by a script that lets the tables stand each where its kind does?
	.text
	.globl	one
	.type	one, %function
one:	adr	x0, two
	ret
	.size	one, .-one
	.globl	two
	.type	two, %function
two:	bl	three
	ret
	.size	two, .-two
	.hidden	three
	.globl	three
	.type	three, %function
three:	ret
	.size	three, .-three
	.section .rodata, "a"
	.balign	8
	.quad	one - .
