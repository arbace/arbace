# riscv64 on the flat dialect (doc/core/SPEC.md §44.6), the twin of mach-amd64-switch-call: a tail call to what a function has returned in a0, in a function that
# holds a switch and has made a sum in a0 before that call.
# exit: 37
	.text
	.globl	_start
	.type	_start, @function
_start:	li	a0, 0
	call	picked
	mv	s0, a0
	li	a0, 1
	call	picked
	add	a0, a0, s0
	li	a7, 93
	ecall
	.size	_start, .-_start
	.globl	picked
	.type	picked, @function
picked:	la	a4, .Ltable
	slli	a5, a0, 2
	add	a5, a5, a4
	lw	a5, 0(a5)
	add	a5, a5, a4
	jr	a5
.Lzero:	li	a0, 7
	ret
.Lone:	mv	s1, ra
	add	a0, a0, a5
	call	pick
	mv	ra, s1
	jr	a0
	.size	picked, .-picked
	.globl	pick
	.type	pick, @function
pick:	la	a0, last
	ld	a0, 0(a0)
	ret
	.size	pick, .-pick
	.globl	thirty
	.type	thirty, @function
thirty:	li	a0, 30
	ret
	.size	thirty, .-thirty
	.section .rodata
	.p2align 2
.Ltable:	.word	.Lzero - .Ltable, .Lone - .Ltable
	.data
	.p2align 3
last:	.dword	thirty
