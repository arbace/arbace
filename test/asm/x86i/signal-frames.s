# x86i's hand-written program (emu-signals-1224; the signals are crt's, the frames x86i's). Each line: a step's number and its value.
# 1: rt_sigprocmask(SIG_BLOCK, &m, &m) blocks what m held: SIGUSR1 sent, none handled. 2-3: unblocked, its handler starts with MXCSR 1f80 and
# XMM1 zero whatever the code before had; 4-5: that code has its own again. 6-7: rt_sigsuspend with a signal pending: EINTR, its handler run,
# and 8: the mask as before. 9-10: SA_RESETHAND leaves the action SIG_DFL and its flags, but for one Linux does not know (0x400).
# 11: SIGUSR1 (its handler, SIGUSR2 in its mask) and SIGUSR2 (SIG_DFL) unblocked at once: the handler first, then the end by SIGUSR2.
# exit: 140
# judge: cpu
# with: lib/hex.s
	.globl	_start
	.text
_start:
	movq	$0x800, act+24(%rip)
	mov	$10, %edi
	call	action
	mov	$0, %edi
	movq	$0x200, set(%rip)
	lea	set(%rip), %rdx
	call	mask
	mov	$10, %edi
	call	send
	mov	$1, %edi
	mov	count(%rip), %rsi
	call	put_hex2
	ldmxcsr	csr(%rip)
	movups	pattern(%rip), %xmm1
	movq	$0x200, set(%rip)
	mov	$1, %edi
	xor	%edx, %edx
	call	mask
	stmxcsr	now(%rip)
	movq	%xmm1, %r12
	mov	$4, %edi
	mov	now(%rip), %esi
	call	put_hex2
	mov	$5, %edi
	mov	%r12, %rsi
	call	put_hex2
	# 6
	mov	$0, %edi
	xor	%edx, %edx
	call	mask
	mov	$10, %edi
	call	send
	movq	$0, set(%rip)
	lea	set(%rip), %rdi
	mov	$8, %esi
	mov	$130, %eax
	syscall
	mov	$6, %edi
	mov	%rax, %rsi
	call	put_hex2
	mov	$7, %edi
	mov	count(%rip), %rsi
	call	put_hex2
	mov	$0, %edi
	lea	set(%rip), %rdx
	call	mask
	mov	$8, %edi
	mov	set(%rip), %rsi
	call	put_hex2
	# 9
	movq	$0xffffffff84000404, act+8(%rip)
	mov	$12, %edi
	call	action
	mov	$12, %edi
	call	send
	mov	$12, %edi
	xor	%esi, %esi
	lea	act(%rip), %rdx
	mov	$8, %r10d
	mov	$13, %eax
	syscall
	mov	$9, %edi
	mov	act(%rip), %rsi
	call	put_hex2
	mov	$10, %edi
	mov	act+8(%rip), %rsi
	call	put_hex2
	# 11
	movq	$0xa00, set(%rip)
	mov	$0, %edi
	xor	%edx, %edx
	call	mask
	mov	$10, %edi
	call	send
	mov	$12, %edi
	call	send
	mov	$11, %edi
	mov	count(%rip), %rsi
	call	put_hex2
	mov	$1, %edi
	xor	%edx, %edx
	call	mask
	mov	$12, %edi
	mov	count(%rip), %rsi
	call	put_hex2
	mov	$3, %edi
	call	sys_exit

# action: rt_sigaction(rdi, act, 0, 8)
action:
	lea	act(%rip), %rsi
	xor	%edx, %edx
	mov	$8, %r10d
	mov	$13, %eax
	syscall
	ret
# mask: rt_sigprocmask(rdi, set, rdx, 8)
mask:
	lea	set(%rip), %rsi
	mov	$8, %r10d
	mov	$14, %eax
	syscall
	ret
# send: tkill(gettid(), rdi)
send:
	mov	%rdi, %rsi
	mov	$186, %eax
	syscall
	mov	%rax, %rdi
	mov	$200, %eax
	syscall
	ret
handler:
	incq	count(%rip)
	stmxcsr	now(%rip)
	movq	%xmm1, %rbx
	mov	$2, %edi
	mov	now(%rip), %esi
	call	put_hex2
	mov	$3, %edi
	mov	%rbx, %rsi
	call	put_hex2
	movups	other(%rip), %xmm1
	ret
restore:
	mov	$15, %eax
	syscall

	.data
	.balign	8
act:	.quad	handler
	.quad	0x04000004
	.quad	restore
	.quad	0
set:	.quad	0
count:	.quad	0
pattern: .quad	0x1122334455667788, 0x99aabbccddeeff00
other:	.quad	-1, -1
csr:	.long	0x7f80
now:	.long	0
