// The size of a name the script assigns: an object's own, when an object defines it too; none, when the script alone does.
	.text
	.globl	oak, ash, elm
	.weak	yew
	.type	oak, %function
	.type	ash, %function
	.type	yew, %object
oak:	nop
	nop
	.size	oak, 8
ash:	nop
	.size	ash, 4
yew:
elm:	nop
	nop
	nop
	.size	yew, 12
	.data
	.balign	8
	.xword	oak, yew, fir
