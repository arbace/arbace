# CRS23 row 36 (doc/core/SPEC.md §44.11), the review's F1 in riscv64's words: two threads each add 1 to a shared word 30000 times by LR/SC
# with a call between the pair (the callee makes 8 calls more, straight-line); the parent waits for the child's exit by futex on ctid.
# Linux: another thread that ran between the pair takes the reservation, so SC fails and the word is 60000 (exit 0, "ok"); a lost update
# ends with 7.
# exit: 0
# stdout: "ok\n"
	.text
	.globl	_start
_start:
	li	a0, 0x3d0f00
	la	a1, stktop
	la	a2, ptid
	la	a3, tlsblk
	la	a4, ctid
	li	t0, 1
	sw	t0, 0(a4)
	li	a7, 220
	ecall
	beqz	a0, child
	jal	work
wait:	la	a0, ctid
	lw	a2, 0(a0)
	beqz	a2, 3f
	li	a1, 0
	li	a3, 0
	li	a7, 98
	ecall
	j	wait
3:	la	t0, shared
	ld	t1, 0(t0)
	li	t2, 60000
	bne	t1, t2, bad
	li	a0, 1
	la	a1, okmsg
	li	a2, 3
	li	a7, 64
	ecall
	li	a0, 0
	li	a7, 94
	ecall
bad:	li	a0, 7
	li	a7, 94
	ecall
child:	jal	work
	li	a0, 0
	li	a7, 93
	ecall
work:	addi	sp, sp, -16
	sd	ra, 8(sp)
	li	s2, 30000
	la	s3, shared
5:	lr.d.aqrl	t3, (s3)
	jal	inc
	sc.d.aqrl	t4, t3, (s3)
	bnez	t4, 5b
	addi	s2, s2, -1
	bnez	s2, 5b
	ld	ra, 8(sp)
	addi	sp, sp, 16
	ret
inc:	mv	s4, ra
	jal	nop
	jal	nop
	jal	nop
	jal	nop
	jal	nop
	jal	nop
	jal	nop
	jal	nop
	addi	t3, t3, 1
	mv	ra, s4
	ret
nop:	ret
	.data
	.p2align	3
ptid:	.dword	0
ctid:	.dword	0
shared:	.dword	0
tlsblk:	.dword	0, 0
okmsg:	.ascii	"ok\n"
	.bss
	.p2align	4
stk:	.zero	16384
stktop:
