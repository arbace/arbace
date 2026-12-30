# the size of a name the script assigns: an object's own, when an object defines it too; none, when the script alone does
	.text
	.globl	_start, oak, ash, elm
	.weak	yew
	.type	oak, @function
	.type	ash, @function
	.type	yew, @object
_start:	ret
oak:	nop
	nop
	.size	oak, 2
ash:	nop
	.size	ash, 1
yew:
elm:	nop
	nop
	nop
	.size	yew, 3
	.data
	.balign	8
	.quad	oak, yew, fir
