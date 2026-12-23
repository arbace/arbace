# rv64i's program (emu-protect-1223): the kernel's own access to a system call's buffer follows the page's protection, as Linux's
# copy faults (EFAULT, -14), a short count where bytes before the bad page went. Two pages mapped read-write, the second made
# PROT_NONE: write(1) from it answers EFAULT, getrandom of 16 bytes from 8 before it answers 8. The first made PROT_READ:
# readlinkat("/proc/self/exe") into it (rv64i's own write, emu's WriteUser) and getrandom into it (crt's) answer EFAULT. The exit
# status 0, or the number of the failing step; its control (linux_programs.bash) runs it with EMU_INJECT=unchecked, the kernel's
# own write then asking only that the page be mapped (emu's old answer), and must end with 6.
# exit: 0
	.text
	.globl	_start
_start:
	li	a0, 0
	li	a1, 8192
	li	a2, 3
	li	a3, 0x22
	li	a4, -1
	li	a5, 0
	li	a7, 222
	ecall
	bltz	a0, bad1
	mv	s0, a0
	li	t1, 4096
	add	s1, s0, t1
	mv	a0, s1
	li	a1, 4096
	li	a2, 0
	li	a7, 226
	ecall
	bnez	a0, bad2
	li	a0, 1
	mv	a1, s1
	li	a2, 8
	li	a7, 64
	ecall
	li	t0, -14
	bne	a0, t0, bad3
	addi	a0, s1, -8
	li	a1, 16
	li	a2, 0
	li	a7, 278
	ecall
	li	t0, 8
	bne	a0, t0, bad4
	mv	a0, s0
	li	a1, 4096
	li	a2, 1
	li	a7, 226
	ecall
	bnez	a0, bad5
	li	a0, -100
	la	a1, path
	mv	a2, s0
	li	a3, 64
	li	a7, 78
	ecall
	li	t0, -14
	bne	a0, t0, bad6
	mv	a0, s0
	li	a1, 8
	li	a2, 0
	li	a7, 278
	ecall
	li	t0, -14
	bne	a0, t0, bad7
	li	a0, 0
	j	out
bad1:	li	a0, 1
	j	out
bad2:	li	a0, 2
	j	out
bad3:	li	a0, 3
	j	out
bad4:	li	a0, 4
	j	out
bad5:	li	a0, 5
	j	out
bad6:	li	a0, 6
	j	out
bad7:	li	a0, 7
out:	li	a7, 93
	ecall

	.data
path:	.asciz	"/proc/self/exe"
