# rv64i's programs' library (RV7): the self-checking programs' end and output, by write(2) and exit_group(2)
#   pass        "ok\n" on stdout, exit 0
#   fail        a0 the failed check's number: "FAIL " and its two hex digits on stdout, exit with it (a non-zero status)
#   put_hex     a0 as 16 lower-case hexadecimal digits and a newline on stdout; every register kept but t0-t2
	.text
	.globl	pass
	.globl	fail
	.globl	put_hex
pass:
	li	a0, 1
	la	a1, okmsg
	li	a2, 3
	li	a7, 64
	ecall
	li	a0, 0
	li	a7, 94
	ecall
fail:
	mv	s11, a0
	li	a0, 1
	la	a1, failmsg
	li	a2, 5
	li	a7, 64
	ecall
	addi	sp, sp, -16
	andi	t0, s11, 15
	srli	t1, s11, 4
	andi	t1, t1, 15
	la	t2, digits
	add	t1, t2, t1
	lbu	t1, 0(t1)
	sb	t1, 0(sp)
	add	t0, t2, t0
	lbu	t0, 0(t0)
	sb	t0, 1(sp)
	li	t0, 10
	sb	t0, 2(sp)
	li	a0, 1
	mv	a1, sp
	li	a2, 3
	li	a7, 64
	ecall
	andi	a0, s11, 255
	bnez	a0, 1f
	li	a0, 255
1:	li	a7, 94
	ecall
put_hex:
	addi	sp, sp, -64
	sd	a0, 32(sp)
	sd	a1, 40(sp)
	sd	a2, 48(sp)
	sd	a7, 56(sp)
	li	t0, 15
	la	t2, digits
1:	andi	t1, a0, 15
	add	t1, t2, t1
	lbu	t1, 0(t1)
	add	a1, sp, t0
	sb	t1, 0(a1)
	srli	a0, a0, 4
	addi	t0, t0, -1
	bgez	t0, 1b
	li	t1, 10
	sb	t1, 16(sp)
	li	a0, 1
	mv	a1, sp
	li	a2, 17
	li	a7, 64
	ecall
	ld	a0, 32(sp)
	ld	a1, 40(sp)
	ld	a2, 48(sp)
	ld	a7, 56(sp)
	addi	sp, sp, 64
	ret

	.section .rodata
okmsg:	.ascii	"ok\n"
failmsg:	.ascii	"FAIL "
digits:	.ascii	"0123456789abcdef"
