# x86i's hand-written program (x86i-sicode-1226): accesses at addresses that are not canonical (bits 63 to 47 not all the same). No page
# table is walked: a data access raises #GP, one through the stack segment (RSP or RBP the base, push, pop, call, ret) #SS, both with the
# error code 0, and Linux gives SI_KERNEL (128) and the address 0, by SIGSEGV and SIGBUS; CR2 stays the last page fault's. An access whose
# first byte alone is canonical is one too; a canonical address of the kernel's half is a page fault as before.
# Each line pair: the signal and si_code; si_addr and TRAPNO; ERR and CR2; the cases passed, and for a branch to such an
# address, which faults before it does anything, RIP's distance from the branch and RSP's from where it stood.
# exit: 0
# judge: cpu
# with: lib/hex.s
	.globl	_start
	.text
	.macro	case
	lea	1f(%rip), %rax
	mov	%rax, resume(%rip)
	movabs	$0x8000000000000000, %rax
	mov	%rsp, saved(%rip)
	mov	%rsp, saved2(%rip)
	.endm
	.macro	next
1:	mov	saved(%rip), %rsp
	call	report
	.endm
_start:
	and	$-16, %rsp
	mov	$131, %eax
	lea	ss(%rip), %rdi
	xor	%esi, %esi
	syscall
	mov	$11, %edi
	call	install
	mov	$7, %edi
	call	install

	case
	movq	$0, %rcx
	mov	(%rcx), %rcx			# a page fault first: CR2 is 0x18 from here on
1:	mov	$0x18, %ecx
	lea	1f(%rip), %rax
	mov	%rax, resume(%rip)
	mov	(%rcx), %rcx
	next
	case
	mov	(%rax), %rcx			# a load
	next
	case
	movl	$1, 8(%rax)			# a store
	next
	case
	movabs	$0x0000800000000000, %rax	# the first address that is none
	movb	(%rax), %cl
	next
	case
	movabs	$0x00007fffffffffff, %rcx
	mov	-3(%rcx), %rdx			# four bytes canonical, four not
	next
	case
	movabs	$0xffff7fffffffffff, %rcx	# the last that is none
	movb	(%rcx), %dl
	next
	case
	xchg	%rax, %rbp
	mov	(%rbp), %rcx			# by the stack segment
	next
	case
	mov	(%rbp,%rbp), %rcx		# RBP the base: 0 here, a null load through SS, a page fault
	next
	case
	mov	(%rbx,%rbp), %rcx		# RBP the index: by DS
	next
	case
	mov	%ds:(%rbp), %rcx		# DS said: ignored, the stack segment still
	next
	case
	mov	(%rsp,%rbp), %rcx		# RSP the base
	next
	case
	mov	%rbp, %rsp
	push	%rcx
	next
	case
	mov	%rbp, %rsp
	pop	%rcx
	next
	case
	mov	%rbp, %rsp
	call	report
	next
	case
	mov	%rbp, %rsp
	ret
	next
	case
	mov	%rbp, %rsi
	lea	buf(%rip), %rdi
	mov	$4, %ecx
	rep movsb				# from it
	next
	case
	mov	%rbp, %rdi
	mov	$4, %ecx
	rep stosb				# to it
	next
	case
	movdqa	(%rbp), %xmm0
	next
	case
	movups	%xmm0, (%rax)
	next
	case
	lock addl $1, (%rax)
	next
	case
	movabs	$0xffff800000000000, %rcx	# canonical, the kernel's: a page fault
	mov	(%rcx), %rcx
	next
	movabs	$0x0000800000000000, %rbp
	case
	lea	2f(%rip), %rcx
	mov	%rcx, at(%rip)
2:	jmp	*%rbp
	next
	case
	lea	2f(%rip), %rcx
	mov	%rcx, at(%rip)
2:	call	*%rbp
	next
	case
	push	%rbp
	mov	%rsp, saved2(%rip)
	lea	2f(%rip), %rcx
	mov	%rcx, at(%rip)
2:	ret
	next
	case
	lea	2f(%rip), %rcx
	mov	%rcx, at(%rip)
2:	leave
	next
	xor	%edi, %edi
	call	sys_exit

install:
	mov	$13, %eax
	lea	act(%rip), %rsi
	xor	%edx, %edx
	mov	$8, %r10d
	syscall
	ret

report:	mov	count(%rip), %rdi
	mov	%rcx, %rsi
	jmp	put_hex2

handler:
	mov	%rdi, %r12
	mov	%rsi, %r13
	mov	%rdx, %r14
	incq	count(%rip)
	movslq	8(%r13), %rsi
	call	put_hex2
	mov	16(%r13), %rdi
	mov	200(%r14), %rsi
	call	put_hex2
	mov	192(%r14), %rdi
	mov	216(%r14), %rsi
	call	put_hex2
	movq	$0, 152(%r14)			# RCX: the case's own no longer
	mov	at(%rip), %rax
	test	%rax, %rax
	jz	1f
	mov	168(%r14), %rdi
	sub	%rax, %rdi
	mov	160(%r14), %rsi
	sub	saved2(%rip), %rsi
	call	put_hex2
1:
	mov	resume(%rip), %rax
	mov	%rax, 168(%r14)			# RIP
	ret
restorer:
	mov	$15, %eax
	syscall

	.data
	.balign	8
act:	.quad	handler, 0x0c000004, restorer, 0
ss:	.quad	altstack, 0, 16384
	.bss
	.balign	16
	.lcomm	altstack, 16384
	.lcomm	resume, 8
	.lcomm	saved, 8
	.lcomm	saved2, 8
	.lcomm	at, 8
	.lcomm	count, 8
	.lcomm	buf, 16
