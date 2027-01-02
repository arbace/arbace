# the distance to a weak name nobody defines: ld refuses it too in a program that moves
	.text
	.globl _start
_start: leaq nobody(%rip), %rax
	.weak nobody
