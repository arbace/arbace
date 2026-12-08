# rv64i's program (RV7's torture triage, doc/asm/RISCV64-SURVEY.md "As built: RV7, the torture triage"): a weak alias of a local
# function, `.weak wk; wk = impl_weak`, as musl's lite_malloc.c makes __libc_malloc_impl of __simple_malloc, with a strong
# definition of wk in another object (lib/strong-alias.s, mallocng's role). The relocations against wk stay against wk (llvm-mc's
# rule), so the call, the address and the data word all reach the strong wk, which returns 0; a local alias, `loc = impl_weak`,
# is resolved as a label is (7). Before the fix the assembler resolved wk to impl_weak: the call returned 7 (malloc's block from
# the bump allocator, free's crash).
# with: lib/strong-alias.s
# exit: 0
# stdout: ""
	.section .text.impl,"ax",@progbits
impl_weak:
	li	a0, 7
	ret

	.text
	.globl	_start
_start:
	call	wk
	mv	s0, a0
	la	t0, wkp
	ld	t1, 0(t0)
	la	t2, wk
	bne	t1, t2, bad
	lla	t3, impl_weak
	beq	t1, t3, bad
	call	loc
	li	t4, 7
	bne	a0, t4, bad
	mv	a0, s0
	li	a7, 93
	ecall
bad:	li	a0, 1
	li	a7, 93
	ecall

	.data
	.p2align 3
wkp:	.quad	wk

	.weak	wk
	.type	wk,@function
wk = impl_weak
loc = impl_weak
