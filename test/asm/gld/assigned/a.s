# what a symbol the script assigns takes from the one it is assigned from (its type and visibility), a place in a condition, and names that are numbers
	.text
	.globl gh,fd,fi,ah
	.type gh,@function
	.type fd,@function
	.type fi,@function
	.type ah,@function
	.hidden gh
	.internal fi
gh:	ret
fd:	ret
fi:	ret
ah:	ret
	.globl _start,s0,s27342
_start:	ret
s0:	ret
s27342:	ret
	.quad u1,u2,u3,u4
	.hidden u2
	.protected u3
	.internal u4
	.data
	.globl ob,no
	.type ob,@object
	.protected ob
ob:	.long 0
no:	.long 0
