// Which of the names a script provides take a number before the weak ones'.
	.text
	.globl	base
base:	nop
	.weak	absent
	.hidden	one, two, called, internal_one, assigned, shy
	.internal internal_one
	adr	x0, one			// takes one
	adr	x0, two			// named by another object too: none
	bl	called			// called: none
	adr	x0, internal_one	// takes one
	adr	x0, assigned		// not provided, assigned: none
	adr	x0, shy			// PROVIDE_HIDDEN: none
	.data
	.balign	8
	.xword	absent
