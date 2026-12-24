# x86i's hand-written program (emu-top-1224; x86i's signals over crt's): a signal the program sends itself while it is blocked ends the
# program, or runs its handler, once it is unblocked. SIGTERM sent in a handler whose sa_mask holds it: its own handler runs after the
# first's return (rt_sigreturn gives the mask back), once; SIGTERM sent again there under SIG_BLOCK and SIG_SETMASK, twice, runs it once; then
# SIGABRT sent while blocked, as musl's raise and abort do, and unblocked: the end by it. Before, crt never heard a handler's mask, and the end
# that rt_sigprocmask met in it was dropped: abort() ran on into its hlt, 139. Each line: a step's number and its value.
# exit: 134
# judge: cpu
# with: lib/hex.s
	.globl	_start
	.text
_start:
	# 1: SIGUSR1's handler, SIGTERM in its mask; 2: SIGTERM's
	lea	usr1(%rip), %rax
	mov	%rax, act(%rip)
	movq	$0x4000, act+24(%rip)
	mov	$10, %edi
	call	action
	lea	term(%rip), %rax
	mov	%rax, act(%rip)
	movq	$0, act+24(%rip)
	movq	$0x04000000, act+8(%rip)
	mov	$15, %edi
	call	action
	# 3: SIGUSR1 sent; 4: SIGTERM came once
	mov	$10, %edi
	call	send
	mov	$3, %edi
	mov	%rax, %rsi
	call	put_hex2
	mov	$4, %edi
	mov	count(%rip), %rsi
	call	put_hex2
	# 5: SIGTERM blocked, sent twice, none came; 6: the mask set empty, one came
	movq	$0x4000, set(%rip)
	mov	$0, %edi
	call	mask
	mov	$15, %edi
	call	send
	mov	$15, %edi
	call	send
	mov	$5, %edi
	mov	count(%rip), %rsi
	call	put_hex2
	movq	$0, set(%rip)
	mov	$2, %edi
	call	mask
	mov	$6, %edi
	mov	count(%rip), %rsi
	call	put_hex2
	# 7: SIGABRT blocked and sent: the program runs on; unblocked: its end
	movq	$0x20, set(%rip)
	mov	$0, %edi
	call	mask
	mov	$6, %edi
	call	send
	mov	$7, %edi
	mov	%rax, %rsi
	call	put_hex2
	mov	$1, %edi
	call	mask
	mov	$8, %edi
	mov	$8, %esi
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
# mask: rt_sigprocmask(rdi, set, 0, 8)
mask:
	lea	set(%rip), %rsi
	xor	%edx, %edx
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
# usr1: 0: its si_code, SI_TKILL; SIGTERM sent, blocked here
usr1:
	movslq	8(%rsi), %rsi
	xor	%edi, %edi
	call	put_hex2
	mov	$15, %edi
	call	send
	mov	$1, %edi
	mov	count(%rip), %rsi
	jmp	put_hex2
term:
	incq	count(%rip)
	mov	$2, %edi
	mov	count(%rip), %rsi
	jmp	put_hex2
restore:
	mov	$15, %eax
	syscall

	.data
	.balign	8
act:	.quad	0
	.quad	0x04000004
	.quad	restore
	.quad	0
set:	.quad	0
count:	.quad	0
