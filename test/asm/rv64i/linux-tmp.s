# rv64i's program (RV7's torture triage: the guest's /tmp confined, emu.MapTmp): it creates /tmp/rv64i-tmp-probe, writes "ok\n",
# closes it and reads it back through another spelling, /tmp//./rv64i-tmp-probe. Run with RV64I_TMPDIR (test/asm/rv64i/check.bash
# gives each run a directory of its own), the file must be found there and the host's /tmp must hold none: check.bash makes the run's
# status 99 otherwise. Control c25 runs it with RV64I_TMPDIR a directory that does not exist: the open fails (exit 1), as it must.
# exit: 0
# stdout: ""
	.text
	.globl	_start
_start:
	li	a0, -100
	la	a1, path
	li	a2, 0x241
	li	a3, 420
	li	a7, 56
	ecall
	bltz	a0, bad1
	mv	s0, a0
	mv	a0, s0
	la	a1, msg
	li	a2, 3
	li	a7, 64
	ecall
	li	t0, 3
	bne	a0, t0, bad2
	mv	a0, s0
	li	a7, 57
	ecall
	li	a0, -100
	la	a1, path2
	li	a2, 0
	li	a3, 0
	li	a7, 56
	ecall
	bltz	a0, bad3
	la	a1, buf
	li	a2, 16
	li	a7, 63
	ecall
	li	t0, 3
	bne	a0, t0, bad4
	la	t1, buf
	lbu	t2, 0(t1)
	li	t3, 111
	bne	t2, t3, bad4
	li	a0, 0
	li	a7, 93
	ecall
bad1:	li	a0, 1
	j	out
bad2:	li	a0, 2
	j	out
bad3:	li	a0, 3
	j	out
bad4:	li	a0, 4
out:	li	a7, 93
	ecall

	.data
path:	.asciz	"/tmp/rv64i-tmp-probe"
path2:	.asciz	"/tmp//./rv64i-tmp-probe"
msg:	.ascii	"ok\n"
	.bss
buf:	.zero	16
