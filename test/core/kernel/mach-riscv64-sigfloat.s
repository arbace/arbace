# riscv64 on the flat dialect (doc/core/SPEC.md §44.10), the twin of mach-amd64-sigfloat: fcsr in a signal's context (uc at 688). The program rounds down and has raised
# the inexact flag; the handler reads both there, and gives it the mode up and the division by zero's flag alone. The status names the step.
# exit: 0
	.text
	.globl	_start
_start:	li	s6, 1
	la	a1, act
	la	t1, handler
	sd	t1, 0(a1)
	li	t1, 4
	sd	t1, 8(a1)
	sd	zero, 16(a1)
	li	a0, 10
	li	a2, 0
	li	a3, 8
	li	a7, 134
	ecall
	bnez	a0, fail
	fsrmi	2
	li	t0, 1
	fcvt.d.w	fa0, t0
	li	t0, 3
	fcvt.d.w	fa1, t0
	fdiv.d	fa2, fa0, fa1
	li	a7, 172
	ecall
	li	a1, 10
	li	a7, 129
	ecall
	li	s6, 2
	la	t0, seen
	ld	t0, 0(t0)
	li	t1, 0x41
	bne	t0, t1, fail
	li	s6, 3
	frcsr	t0
	li	t1, 0x68
	bne	t0, t1, fail
	li	a0, 0
	li	a7, 93
	ecall
fail:	mv	a0, s6
	li	a7, 93
	ecall

handler:
	lwu	t0, 688(a2)
	la	t1, seen
	sd	t0, 0(t1)
	li	t0, 0x68
	sw	t0, 688(a2)
	ret

	.data
	.p2align 3
act:	.zero	24
seen:	.dword	0
