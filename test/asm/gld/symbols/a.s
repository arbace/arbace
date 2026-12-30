# symbols: strong over weak, weak and undefined, visibility, absolute ones, a file that names itself and one that doesn't
	.file "named.c"
	.text
	.globl _start
_start:	call w
	call *there(%rip)
	mov $big, %eax
	lea maybe(%rip), %rax
	.data
there:	.quad w, maybe, abs1, h1
	.long abs1, neg
	.weak maybe
	.weak w
	.type w,@object
w:	.quad 0
	.weak w2
w2:	.quad 1
	.globl abs1
abs1 = 0x77
	.globl big
big = 0x80000001
neg = -5
	.hidden h1
	.globl h1
	.quad given
