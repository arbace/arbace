# rv64i's program (crt-dirfd-1225): execve keeps ITIMER_REAL. SIGALRM blocked, the timer armed for 0.2 s and every 0.05 s after, and the program
# starts itself again with an argument: the image finds 40 the timer armed with its interval, 41 SIGALRM by sigtimedwait within 5 s and 42 the
# next one. Before, the new image had no timer and 40 failed: an alarm set for a program was never sent. The exit status 0, or the number of the
# failing step.
# exit: 0
	.text
	.globl	_start
_start:
	ld	s0, 0(sp)
	ld	s1, 8(sp)
	slli	s10, s0, 3
	add	s10, s10, sp
	addi	s10, s10, 16
	li	t0, 2
	beq	s0, t0, image
	li	s4, 1
	li	a0, 0
	la	a1, alrm
	li	a2, 0
	li	a3, 8
	li	a7, 135
	ecall
	bnez	a0, fail
	li	s4, 2
	li	a0, 0
	la	a1, timer
	li	a2, 0
	li	a7, 103
	ecall
	bnez	a0, fail
	li	s4, 3
	mv	a0, s1
	la	a1, args
	sd	s1, 0(a1)
	la	t0, again
	sd	t0, 8(a1)
	mv	a2, s10
	li	a7, 221
	ecall
	j	fail
image:
	li	s4, 40
	li	a0, 0
	la	a1, now
	li	a7, 102
	ecall
	bnez	a0, fail
	la	t0, now
	ld	t1, 8(t0)
	li	t2, 50000
	bne	t1, t2, fail
	li	s4, 41
	call	wait
	bne	a0, t0, fail
	li	s4, 42
	call	wait
	bne	a0, t0, fail
	li	a0, 0
	j	out
fail:	mv	a0, s4
out:	li	a7, 93
	ecall
wait:	la	a0, alrm
	li	a1, 0
	la	a2, five
	li	a3, 8
	li	a7, 137
	ecall
	li	t0, 14
	ret
	.data
	.align	3
alrm:	.quad	0x2000
timer:	.quad	0, 50000, 0, 200000
now:	.quad	0, 0, 0, 0
five:	.quad	5, 0
args:	.quad	0, 0, 0
again:	.asciz	"again"
