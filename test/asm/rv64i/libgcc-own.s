# rv64i's program (RV9+, the torture's flags and libgcc, doc/asm/RISCV64-SURVEY.md): Arbace's own __clrsbdi2 and __clrsbsi2
# (lib/libgcc-own.s, the libgcc routines compiler-rt lacks, which gcc 16's builtin-bitops-1 calls), each against the values GCC's
# manual defines: the leading redundant sign bits. Exit 0 when every case holds, else the failing case's number.
# with: lib/libgcc-own.s
# exit: 0
# stdout: ""
	.text
	.globl	_start
_start:
	la	s1, cases
	li	s2, 1
1:	ld	a0, 0(s1)
	ld	s3, 8(s1)
	ld	s4, 16(s1)
	beqz	s4, 3f
	ld	a0, 0(s1)
	call	__clrsbdi2
	bne	a0, s3, bad
	ld	a0, 0(s1)
	ld	s5, 24(s1)
	call	__clrsbsi2
	bne	a0, s5, bad
	addi	s1, s1, 32
	addi	s2, s2, 1
	j	1b
3:	li	a0, 0
	li	a7, 93
	ecall
bad:	mv	a0, s2
	li	a7, 93
	ecall

	.data
	.p2align 3
# [A  __clrsbdi2(A)  1  __clrsbsi2((int)A)] a case; a 0 in the third word ends the table
cases:
	.quad	0, 63, 1, 31
	.quad	-1, 63, 1, 31
	.quad	1, 62, 1, 30
	.quad	-2, 62, 1, 30
	.quad	0x7fffffffffffffff, 0, 1, 31
	.quad	0x8000000000000000, 0, 1, 31
	.quad	0x0000000080000000, 31, 1, 0
	.quad	0xffffffff7fffffff, 31, 1, 0
	.quad	0x00000000ffff0000, 31, 1, 15
	.quad	0x4000, 48, 1, 16
	.quad	0x3fffffffffffffff, 1, 1, 31
	.quad	0x0000000040000000, 32, 1, 0
	.quad	0, 0, 0, 0
