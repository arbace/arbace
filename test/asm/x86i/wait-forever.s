# x86i's hand-written program (crt-wait-forever-1224; a wait nothing can end): pause with one thread, no timer and no child, SIGTERM's handler set.
# Linux waits for a signal from outside the program, which crt never sees: x86i ends the program by name (crt's deadlock fault: its words on the
# standard error, SIGABRT's status 134), where pause had answered EFAULT and the program ran on (its status then 1). First a wait that can end:
# rt_sigsuspend with SIGUSR1 pending and unblocked by its mask runs the handler and answers EINTR (else the status 2).
# exit: 134
# cpu: none
	.globl	_start
	.text
_start:
	mov	$10, %edi			# SIGUSR1
	call	action
	mov	$15, %edi			# SIGTERM
	call	action
	movq	$0x200, set(%rip)		# SIGUSR1 blocked
	mov	$14, %eax			# rt_sigprocmask(SIG_BLOCK, &set, NULL, 8)
	xor	%edi, %edi
	lea	set(%rip), %rsi
	xor	%edx, %edx
	mov	$8, %r10d
	syscall
	mov	$39, %eax			# kill(getpid(), SIGUSR1)
	syscall
	mov	%eax, %edi
	mov	$10, %esi
	mov	$62, %eax
	syscall
	movq	$0, set(%rip)
	mov	$130, %eax			# rt_sigsuspend(&set, 8)
	lea	set(%rip), %rdi
	mov	$8, %esi
	syscall
	mov	$2, %edi
	cmp	$-4, %rax
	jne	exit
	cmpl	$1, ran(%rip)
	jne	exit
	mov	$34, %eax			# pause()
	syscall
	mov	$1, %edi
exit:
	mov	$231, %eax
	syscall
action:						# rt_sigaction(edi, {handler, SA_RESTORER, restore, 0}, NULL, 8)
	mov	$13, %eax
	lea	act(%rip), %rsi
	xor	%edx, %edx
	mov	$8, %r10d
	syscall
	ret
handler:
	incl	ran(%rip)
	ret
restore:
	mov	$15, %eax
	syscall
	.data
	.balign	8
act:	.quad	handler, 0x04000000, restore, 0
set:	.quad	0
ran:	.long	0
