# What a machine leaves unknown at its start, and store-exclusives that fail for nothing (doc/asm/KERNEL-EMU-SURVEY.md §8, "What the machine lets pass"): a kernel that takes
# such memory or a register for zero, or a store-exclusive for one that never fails, is told apart by a run with both. The pattern and the count are this machine's.
# with: lib/virt.s
# section-start: .text=0x40200000
# run: --litter --fickle 3
# stdout: "given 0000000000000000 0000000000000000 0000000000000000 aaaaaaaaaaaaaaaa aaaaaaaaaaaaaaaa\n"
# stdout: "registers aaaaaaaaaaaaaaaa aaaaaaaaaaaaaaaa aaaaaaaaaaaaaaaa\n"
# stdout: "memory aaaaaaaaaaaaaaaa 0000000000000000\n"
# stdout: "stores 0000000000000000 0000000000000000 0000000000000001 0000000000000000 0000000000000000 0000000000000001\n"
# stdout: "counted 0000000000000064\n"
# stdout: "end\n"
	.globl	_start
	.text
	.macro	name text
	adr	x0, 7f
	bl	say
	b	8f
7:	.asciz	"\text"
	.balign	4
8:
	.endm
	.macro	show reg
	mov	x0, \reg
	bl	hex
	.endm
_start:	mov	x21, x1
	mov	x22, x2
	mov	x23, x3
	mov	x24, x4
	mov	x25, x30
	mrs	x26, sp_el0
	mrs	x27, tpidr_el1
	mrs	x28, mair_el1
	bl	v_init
	name	"given"
	show	x21
	show	x22
	show	x23
	show	x24
	show	x25
	bl	nl
	name	"registers"
	show	x26
	show	x27
	show	x28
	bl	nl
	name	"memory"
	ldr	x1, =0x43000000			// where nothing was loaded, and what this file says is zero
	ldr	x20, [x1]
	show	x20
	adr	x1, empty
	ldr	x20, [x1]
	show	x20
	bl	nl
	name	"stores"
	adr	x1, cell
	mov	x3, #6
1:	ldxr	x2, [x1]
	stxr	w4, x2, [x1]
	show	x4
	subs	x3, x3, #1
	b.ne	1b
	bl	nl
	name	"counted"
	mov	x3, #100
2:	ldxr	x2, [x1]
	add	x2, x2, #1
	stxr	w4, x2, [x1]
	cbnz	w4, 2b
	subs	x3, x3, #1
	b.ne	2b
	ldr	x20, [x1]
	show	x20
	bl	nl
	b	finish

	.ltorg
	.balign	16
cell:	.quad	0
	.bss
	.balign	16
empty:	.space	64
