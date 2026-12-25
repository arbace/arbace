# asm-indirect-1225 with asm-ordinary-1225 (doc/core/SPEC.md §44.6): a jump through t0 to a case that is also the place the function was called
# from, its own call's. The core takes it for the return it looks like, the registers and the memory the same either way, and stops at the
# next return: "the return address is not the call's". rv64i ends with 2.
# exit: 2
	.text
	.globl	_start
_start:	li	s1, 0
	li	a0, 1
	call	rec
	mv	a0, s1
	li	a7, 93
	ecall
	.type	rec, @function
rec:	addi	sp, sp, -16
	sd	ra, 0(sp)
	beqz	a0, 1f
	addi	a0, a0, -1
	call	rec
.Lafter:
	addi	s1, s1, 1
	ld	ra, 0(sp)
	addi	sp, sp, 16
	ret
1:	la	t1, tab
	ld	t0, 0(t1)
	jr	t0
	.size	rec, .-rec
	.section .rodata
	.balign	8
tab:	.quad	.Lafter
