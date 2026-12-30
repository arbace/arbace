# (kernel-obj-read-1226) names that other objects may see: a global name of .L is in the table as any other, defined or not, and a global name
# assigned a number is asked for by its name where it stands before the assignment, a local one written as its number.
# gas: --32
	.text
	.globl	.Lknown
.Lknown: nop
	call	.Lother
	.data
	.long	nine, seven, .Lknown
	.globl	nine
nine = 9
seven = 7
	.long	nine
	.globl	.Lasked
	.long	.Lasked
