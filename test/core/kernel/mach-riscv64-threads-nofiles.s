# crt-silent-1224 (doc/core/SPEC.md §44.11): clone of a thread without CLONE_FILES (musl's flags but that one and CLONE_DETACHED, which Linux ignores: 0x3d0b00). Linux gives it descriptors
# of its own; the evaluator's threads share them all, so the call is refused by name, where it made a thread that shared them. A thread made: 8 (the
# parent) or 9 (the child). The refusal ends the run as SIGSEGV does, 139, which the table holds; its words (clone(..) of a thread) are held by
# nothing: the judge's :traps are 132's alone.
	.text
	.globl	_start
_start:	li	a0, 0x3d0b00
	la	a1, stktop
	la	a2, ptid
	la	a3, tlsblk
	la	a4, ctid
	li	a7, 220
	ecall
	li	t0, 9
	beqz	a0, 1f
	li	t0, 8
1:	mv	a0, t0
	li	a7, 94
	ecall
	.bss
	.align	4
ptid:	.space	8
ctid:	.space	8
tlsblk:	.space	64
	.space	4096
stktop:	.space	16
