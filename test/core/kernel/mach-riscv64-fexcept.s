# CRS23 A5 (doc/core/SPEC.md §44.6): floats' exceptions that nothing reads are kept nowhere. f divides and adds and returns, so what it sets
# is its caller's after the call; nothing reads fflags, so no operation works out its exceptions: the text has at most :lines' lines. The
# control :exceptions-always keeps them all, and f's return hands them back, each operation's worked out. (mach-riscv64-fma's operations
# are followed by nothing but exit, which does not come back, so there the mutant has nothing to show.) (1/3 + 3)/3 + 3, to zero: 4
# exit: 4
	.text
	.globl	_start
	.type	_start,@function
_start:	li	t0, 1
	fcvt.d.l	fa0, t0
	li	t0, 3
	fcvt.d.l	fa1, t0
	call	f
	call	f
	fcvt.l.d	a0, fa0, rtz
	li	a7, 93
	ecall
	.size	_start, .-_start

	.type	f,@function
f:	fdiv.d	fa0, fa0, fa1
	fadd.d	fa0, fa0, fa1
	ret
	.size	f, .-f
