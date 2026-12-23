# The source of asm-riscv64-places.edn (assembled with +relax by Arbace's assembler; doc/core/SPEC.md §40.3): what names a place inside a
# function, and what does not.
	.text
	.globl	table_jump
	.type	table_jump, @function
table_jump:
	li	a1, 2
	c.beqz	a0, .Lcase0		# compressed, by a relocation
	bgeu	a0, a1, .Lother
	slli	a0, a0, 3
	la	a1, cases
	add	a1, a1, a0
	ld	a1, 0(a1)
	jr	a1			# through a table in another section
.Lcase0:
	li	a0, 10
	ret
.Lcase1:
	li	a0, 11
	ret
.Lother:
	c.j	.Lcase1
	.size	table_jump, .-table_jump
	.p2align	4		# padding, instructions as any others
	.globl	pick
	.type	pick, @gnu_indirect_function
pick:
	c.j	.Ltail			# compressed, by a relocation
	la	a0, chosen
.Ltail:
	ret
	.size	pick, .-pick
	.type	chosen, @function
chosen:
	jal	t0, saved		# the other link register
	jalr	t1, 0(a0)		# no link register: a jump that leaves an address
$done:					# no mapping symbol
	jr	t1
	.size	chosen, .-chosen
	.type	saved, @function
saved:
	mv	a1, a0
	.globl	inner			# a global symbol of no type: another file may come in here
inner:
	addi	a0, a0, 1
	jr	t0			# a return, by that register
	.size	saved, .-saved

	.section	.rodata
	.p2align	3
cases:
	.quad	.Lcase0
	.quad	table_jump+26
