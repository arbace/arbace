# x86i's hand-written program (emu-signals-1224; the waits): SIGALRM's handler ends a wait, as on Linux, by ITIMER_REAL of 5 ms: 1 pause and 2
# nanosleep: EINTR; 3 a read of an empty pipe under SA_RESTART, made again after the handler, which writes a byte: 1; 4 the read without the
# flag: EINTR; 5 a loop that makes no system call: the handler runs in it; 6 ppoll with a signal mask that lets the blocked SIGALRM come: EINTR,
# and the mask as before. Before, no wait ran a handler, and the program saw the kernel's own 512 and 514. The exit status 0, or the number of
# the failing step (the same on this CPU, run by hand: no lockstep, whose native comes to a timer's signal at an instruction of its own).
# exit: 0
# cpu: none
	.globl	_start
	.text
_start:
	call	action
	mov	$1, %ebp
	call	timer
	mov	$34, %eax
	syscall
	cmp	$-4, %rax
	jne	fail
	cmpq	$1, count(%rip)
	jne	fail
	mov	$2, %ebp
	call	timer
	lea	long(%rip), %rdi
	xor	%esi, %esi
	mov	$35, %eax
	syscall
	cmp	$-4, %rax
	jne	fail
	cmpq	$2, count(%rip)
	jne	fail
	mov	$3, %ebp
	lea	pipe(%rip), %rdi
	mov	$22, %eax
	syscall
	test	%eax, %eax
	jne	fail
	movq	$0x14000000, act+8(%rip)
	call	action
	call	timer
	call	read
	cmp	$1, %rax
	jne	fail
	mov	$4, %ebp
	movq	$0x04000000, act+8(%rip)
	call	action
	call	timer
	call	read
	cmp	$-4, %rax
	jne	fail
	mov	$5, %ebp
	call	timer
	mov	$200000000, %ecx
1:	cmpq	$5, count(%rip)
	je	2f
	dec	%ecx
	jnz	1b
	jmp	fail
2:	mov	$6, %ebp
	xor	%edi, %edi
	lea	set(%rip), %rsi
	xor	%edx, %edx
	mov	$8, %r10d
	mov	$14, %eax
	syscall
	call	timer
	xor	%edi, %edi
	xor	%esi, %esi
	lea	long(%rip), %rdx
	lea	none(%rip), %r10
	mov	$8, %r8d
	mov	$271, %eax
	syscall
	cmp	$-4, %rax
	jne	fail
	cmpq	$6, count(%rip)
	jne	fail
	xor	%edi, %edi
	xor	%esi, %esi
	lea	set(%rip), %rdx
	mov	$8, %r10d
	mov	$14, %eax
	syscall
	cmpq	$0x2000, set(%rip)
	jne	fail
	xor	%ebp, %ebp
fail:	mov	%ebp, %edi
	mov	$231, %eax
	syscall

# action: rt_sigaction(SIGALRM, act, 0, 8)
action:
	mov	$14, %edi
	lea	act(%rip), %rsi
	xor	%edx, %edx
	mov	$8, %r10d
	mov	$13, %eax
	syscall
	ret
# timer: setitimer(ITIMER_REAL, once, 0)
timer:
	xor	%edi, %edi
	lea	once(%rip), %rsi
	xor	%edx, %edx
	mov	$38, %eax
	syscall
	ret
read:	mov	pipe(%rip), %edi
	lea	byte(%rip), %rsi
	mov	$1, %edx
	xor	%eax, %eax
	syscall
	ret
handler:
	incq	count(%rip)
	cmp	$3, %ebp
	jne	1f
	mov	pipe+4(%rip), %edi
	lea	byte(%rip), %rsi
	mov	$1, %edx
	mov	$1, %eax
	syscall
1:	ret
restore:
	mov	$15, %eax
	syscall

	.data
	.balign	8
act:	.quad	handler
	.quad	0x04000000
	.quad	restore
	.quad	0
once:	.quad	0, 0, 0, 5000
long:	.quad	3, 0
set:	.quad	0x2000
none:	.quad	0
count:	.quad	0
pipe:	.quad	0
byte:	.quad	0
