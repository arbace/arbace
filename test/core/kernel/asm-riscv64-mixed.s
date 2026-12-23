# The source of asm-riscv64-mixed.edn (assembled without +relax) and asm-riscv64-relax.edn (with it) by Arbace's assembler
# (doc/core/SPEC.md §40.3): what one function alone does not show of a code section.
	.text
	nop				# before the first function: an anonymous one, which runs on into it
	.globl	first
	.type	first, @function
first:
first_alias:				# a second symbol at the place
	addi	sp, sp, -16
	sd	ra, 8(sp)
	call	outside			# a call by relocation
	jal	ra, second		# a call inside the section
	jal	t0, .Lmid		# a call into this function's own code
	blt	a0, a1, second		# a conditional branch to another function
.Lmid:
	bgtz	a0, .Lfar
	ld	ra, 8(sp)
	addi	sp, sp, 16
	tail	outside
.Lfar:
	la	a0, table
	lw	a1, 0(a0)
	jr	a1			# an indirect jump
	.size	first, .-first
	.type	table, @object
table:					# data between instructions
	.word	0, 0xffffffff
	.quad	outside			# with a relocation on it
	.size	table, .-table
	.type	second, @function
second:
	lr.d.aq	a2, (a0)
	sc.d.rl	a3, a2, (a0)
	bnez	a3, second
	fadd.d	fa0, fa0, fa1, rtz
	csrr	a4, fcsr
	fence	rw, w
	amoadd.w.aqrl zero, a1, (a0)
	j	first+4			# into another function, past its start
	.size	second, .-second
	.type	third, @function
third:
	li	a0, 1
	beqz	a0, third		# falls through past the function's end
	.size	third, .-third
	.type	last, @function
last:
	ecall
	unimp
	ebreak				# stops: mepc is the ebreak itself (§40.3), so nothing falls off the section's end
	.size	last, .-last
end:
