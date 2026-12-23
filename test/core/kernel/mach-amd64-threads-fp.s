# amd64 on the flat dialect (doc/core/SPEC.md §44.11, §46.9): the floats' mode and flags are a thread's own and start as its parent's at clone
# (Linux's fpu_clone copies them): MXCSR rounding up with the inexact flag and x87's control word seen by the child, which then rounds down; the
# parent's stay. And bytes that x87's environment leaves with no value are the memory's, for every thread: the child writes them, the parent
# reads them. The exit status 0, or the failing step's
# exit: 0
	.text
	.globl	_start
_start:	ldmxcsr	up(%rip)		# rounding up, the inexact flag raised by 1/3; x87 rounding up
	movsd	one(%rip), %xmm0
	divsd	three(%rip), %xmm0
	fldcw	cwup(%rip)
	fnstenv	env(%rip)		# at env+12 the address of the last instruction, which has no value here
	movl	$1, %r13d		# 1: clone, as mach-amd64-threads
	movl	$0x3d0f00, %edi
	leaq	stktop(%rip), %rsi
	leaq	ptid(%rip), %rdx
	leaq	ctid(%rip), %r10
	leaq	tlsblk(%rip), %r8
	movl	$1, ctid(%rip)
	movl	$56, %eax
	syscall
	testq	%rax, %rax
	jz	child
	js	fail
1:	movl	$24, %eax		# the child's mode is set when ready is; it goes on only after go
	syscall
	cmpq	$0, ready(%rip)
	je	1b
	movq	seen(%rip), %r13	# 2 to 5: what the child found wrong
	testq	%r13, %r13
	jne	fail
	movl	$6, %r13d		# 6: MXCSR is still this thread's; 7: x87's control word; 8: it still rounds up
	stmxcsr	own(%rip)
	cmpl	$0x5fa0, own(%rip)
	jne	fail
	movl	$7, %r13d
	fnstcw	own(%rip)
	cmpw	$0xb7f, own(%rip)
	jne	fail
	movl	$8, %r13d
	movsd	one(%rip), %xmm0
	divsd	three(%rip), %xmm0
	movq	%xmm0, %rax
	movabsq	$0x3fd5555555555556, %rcx
	cmpq	%rcx, %rax
	jne	fail
	movl	$9, %r13d		# 9: the word the child wrote where the environment had no value
	cmpl	$0x12345678, env+12(%rip)
	jne	fail
	movq	$1, go(%rip)
2:	movl	ctid(%rip), %edx	# the child's exit clears ctid
	testl	%edx, %edx
	jz	3f
	leaq	ctid(%rip), %rdi
	xorl	%esi, %esi
	xorl	%r10d, %r10d
	movl	$202, %eax
	syscall
	jmp	2b
3:	xorl	%r13d, %r13d
fail:	movl	%r13d, %edi
	movl	$231, %eax
	syscall

child:	movl	$2, %ebx		# 2: MXCSR as the parent's at clone, its flag too; 3: x87's control word; 4: the parent's rounding; 5: then its own
	stmxcsr	cown(%rip)
	cmpl	$0x5fa0, cown(%rip)
	jne	4f
	movl	$3, %ebx
	fnstcw	cown(%rip)
	cmpw	$0xb7f, cown(%rip)
	jne	4f
	movl	$4, %ebx
	movsd	one(%rip), %xmm0
	divsd	three(%rip), %xmm0
	movq	%xmm0, %rax
	movabsq	$0x3fd5555555555556, %rcx
	cmpq	%rcx, %rax
	jne	4f
	movl	$5, %ebx
	ldmxcsr	down(%rip)
	fldcw	cwdown(%rip)
	movsd	one(%rip), %xmm0
	divsd	three(%rip), %xmm0
	movq	%xmm0, %rax
	decq	%rcx
	cmpq	%rcx, %rax
	jne	4f
	xorl	%ebx, %ebx
	movl	$0x12345678, env+12(%rip)
4:	movq	%rbx, seen(%rip)
	movq	$1, ready(%rip)
5:	pause
	cmpq	$0, go(%rip)
	je	5b
	xorl	%edi, %edi
	movl	$60, %eax
	syscall

	.data
	.p2align	3
one:	.quad	0x3ff0000000000000
three:	.quad	0x4008000000000000
up:	.long	0x5f80
down:	.long	0x3f80
cwup:	.word	0xb7f
cwdown:	.word	0x77f
	.p2align	3
ptid:	.quad	0
ctid:	.quad	0
seen:	.quad	0
ready:	.quad	0
go:	.quad	0
own:	.quad	0
cown:	.quad	0
env:	.zero	32
tlsblk:	.quad	0, 0
	.bss
	.p2align	4
stk:	.zero	16384
stktop:
