# Arbace's own riscv64 routines for the libgcc entry points the torture packs' compilers call and compiler-rt's builtins (the packs'
# PRODUCER-rtlib, llvm-project 23.1.5) do not hold (RV9+, the torture's flags and libgcc, doc/asm/RISCV64-SURVEY.md): written here from
# the functions' contract as GCC's manual states it ("Integer library routines": __clrsbsi2 and __clrsbdi2 return the number of
# leading redundant sign bits of A, the bits following the most significant one that equal it), not from libgcc's source (GPL with
# the runtime library exception, not vendored: RVS64 (a)). RV64I alone (no Zbb), the LP64 ABI: A in a0, the count in a0.
# Linked by bin/rv64i-torture check after musl's and compiler-rt's objects (taken only by a program that still needs one), and by
# test/asm/rv64i/libgcc-own.s, its check.
	.text
	.p2align 1

# int __clrsbdi2 (long a): a ^ (a >> 63) has a leading zero for every redundant sign bit and one more; 63 when it is 0
	.globl	__clrsbdi2
	.type	__clrsbdi2,@function
__clrsbdi2:
	srai	t0, a0, 63
	xor	a0, a0, t0
	li	t1, 63
	beqz	a0, 2f
	li	t1, -1
1:	bltz	a0, 2f
	slli	a0, a0, 1
	addi	t1, t1, 1
	j	1b
2:	mv	a0, t1
	ret
	.size	__clrsbdi2, .-__clrsbdi2

# int __clrsbsi2 (int a): the 64-bit count of a sign-extended less the 32 bits above it
	.globl	__clrsbsi2
	.type	__clrsbsi2,@function
__clrsbsi2:
	addi	sp, sp, -16
	sd	ra, 8(sp)
	sext.w	a0, a0
	call	__clrsbdi2
	addiw	a0, a0, -32
	ld	ra, 8(sp)
	addi	sp, sp, 16
	ret
	.size	__clrsbsi2, .-__clrsbsi2
