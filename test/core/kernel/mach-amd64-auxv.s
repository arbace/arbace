# mach-auxv-1223 (doc/core/SPEC.md §44.12): the auxiliary vector a static executable finds after its environment, read as musl's start
# reads it. Lowered with Linux's start (the table's :linux-start), the vector after argv's and the environment's ends. Each entry of the
# kinds the lowering puts is printed in its order, one line: its kind, and its value where it is no address of the stack (AT_HWCAP masked
# to the bits the table has meanings for, CPUID.1 EDX's FPU CX8 CMOV SSE SSE2; the euid and the egid as their difference from the uid
# and the gid; AT_PHDR and AT_ENTRY are the executable's own addresses, the same on every run; AT_RANDOM and AT_EXECFN, the stack's,
# the kind alone). Run with an argument, it prints the other kinds too (the processor's own, for the pack): their values except
# AT_SYSINFO_EHDR's, AT_PLATFORM's and AT_BASE_PLATFORM's, addresses.
# Without the vector (the start before mach-auxv), the first entry read is AT_NULL: "0" alone.
# exit: 0
# stdout: "10 6008101\n6 1000\n11 64\n3 200040\n4 38\n5 5\n7 0\n8 0\n9 201158\nb\nc 0\nd\ne 0\n17 0\n19\n1f\n0\n"
	.text
	.globl	_start
_start:	movq	(%rsp), %rcx
	leaq	16(%rsp,%rcx,8), %rbx
1:	movq	(%rbx), %rax
	addq	$8, %rbx
	testq	%rax, %rax
	jnz	1b
	xorl	%r12d, %r12d
	cmpq	$1, %rcx
	setg	%r12b
	leaq	buf(%rip), %r15
	xorl	%r13d, %r13d
	xorl	%r14d, %r14d
next:	movq	(%rbx), %rbp
	movq	8(%rbx), %rsi
	addq	$16, %rbx
	testq	%rbp, %rbp
	jz	done
	cmpq	$16, %rbp
	je	hwcap
	cmpq	$25, %rbp
	je	kind
	cmpq	$31, %rbp
	je	kind
	cmpq	$11, %rbp
	je	uid
	cmpq	$12, %rbp
	je	euid
	cmpq	$13, %rbp
	je	gid
	cmpq	$14, %rbp
	je	egid
	cmpq	$3, %rbp
	je	value
	cmpq	$4, %rbp
	je	value
	cmpq	$5, %rbp
	je	value
	cmpq	$6, %rbp
	je	value
	cmpq	$7, %rbp
	je	value
	cmpq	$8, %rbp
	je	value
	cmpq	$9, %rbp
	je	value
	cmpq	$17, %rbp
	je	value
	cmpq	$23, %rbp
	je	value
	# another kind: printed only with an argument, its value unless it is an address
	testq	%r12, %r12
	jz	next
	cmpq	$33, %rbp
	je	kind
	cmpq	$15, %rbp
	je	kind
	cmpq	$24, %rbp
	je	kind
	jmp	value
hwcap:	andq	$0x6008101, %rsi
	jmp	value
uid:	movq	%rsi, %r13
	jmp	kind
gid:	movq	%rsi, %r14
	jmp	kind
euid:	xorq	%r13, %rsi
	jmp	value
egid:	xorq	%r14, %rsi
	jmp	value
value:	movq	%rbp, %rdi
	call	hex
	movb	$' ', (%r15)
	incq	%r15
	movq	%rsi, %rdi
	call	hex
	jmp	nl
kind:	movq	%rbp, %rdi
	call	hex
nl:	movb	$10, (%r15)
	incq	%r15
	jmp	next
done:	xorl	%edi, %edi
	call	hex
	movb	$10, (%r15)
	incq	%r15
	movl	$1, %edi
	leaq	buf(%rip), %rsi
	movq	%r15, %rdx
	subq	%rsi, %rdx
	movl	$1, %eax
	syscall
	xorl	%edi, %edi
	movl	$60, %eax
	syscall
# hex: %rdi in hexadecimal, no leading zeros, at %r15
hex:	movl	$60, %ecx
	xorl	%r8d, %r8d
2:	movq	%rdi, %r9
	shrq	%cl, %r9
	andl	$15, %r9d
	testq	%r9, %r9
	jnz	3f
	testq	%r8, %r8
	jnz	3f
	testl	%ecx, %ecx
	jz	3f
	jmp	4f
3:	movl	$1, %r8d
	leal	48(%r9), %eax
	leal	87(%r9), %r10d
	cmpl	$10, %r9d
	cmovgel	%r10d, %eax
	movb	%al, (%r15)
	incq	%r15
4:	subl	$4, %ecx
	jge	2b
	ret
	.bss
	.balign	16
buf:	.zero	4096
