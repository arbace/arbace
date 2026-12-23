# rv64i's program (emu-protect-1223): mprotect over a range with a hole, as Linux answers it (mprotect(2): the change is made up
# to the first page that is not mapped, then ENOMEM). Three pages mapped read-write, the third unmapped; mprotect(PROT_READ) over
# all three answers ENOMEM (-12) and has made the first two read-only: getrandom into each answers EFAULT (-14), the kernel's
# write refused by the page's protection. mprotect from the hole on answers ENOMEM. The exit status 0, or the number of the
# failing step; its control (linux_programs.bash) runs it with EMU_INJECT=hole, mprotect then changing nothing over a range with
# a hole (emu's old answer), and must end with 4.
# exit: 0
	.text
	.globl	_start
_start:
	li	a0, 0
	li	a1, 12288
	li	a2, 3
	li	a3, 0x22
	li	a4, -1
	li	a5, 0
	li	a7, 222
	ecall
	bltz	a0, bad1
	mv	s0, a0
	li	t1, 8192
	add	a0, s0, t1
	li	a1, 4096
	li	a7, 215
	ecall
	bnez	a0, bad2
	mv	a0, s0
	li	a1, 12288
	li	a2, 1
	li	a7, 226
	ecall
	li	t0, -12
	bne	a0, t0, bad3
	mv	a0, s0
	li	a1, 8
	li	a2, 0
	li	a7, 278
	ecall
	li	t0, -14
	bne	a0, t0, bad4
	li	t1, 4096
	add	a0, s0, t1
	li	a1, 8
	li	a2, 0
	li	a7, 278
	ecall
	li	t0, -14
	bne	a0, t0, bad5
	li	t1, 8192
	add	a0, s0, t1
	li	a1, 4096
	li	a2, 1
	li	a7, 226
	ecall
	li	t0, -12
	bne	a0, t0, bad6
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
out:	li	a7, 93
	ecall
