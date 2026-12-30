# Instructions that a processor with the registers of the table (a Cortex-A53: no DIT, SSBS, LOR) does not have, and dc ivac to a page that may not be
# written. Each line: ESR, or none. The stdout lines are the processor's, from memory of the manual.
# (doc/asm/KERNEL-EMU-SURVEY.md §8)
# with: lib/virt.s lib/mmu.s
# section-start: .text=0x40200000
# stdout: "msr dit, #1 0000000002000000\n"
# stdout: "msr ssbs, #1 0000000002000000\n"
# stdout: "ldlar 0000000002000000\n"
# stdout: "stllr 0000000002000000\n"
# stdout: "dc ivac, read-only 000000009600014f\n"
# stdout: "end\n"
	.globl	_start
	.text
	.macro	T text, insn
	adr	x0, 2f
	bl	say
	adr	x1, 1f
	adr	x9, resume
	str	x1, [x9]
	\insn
1:	bl	show
	b	3f
2:	.asciz	"\text"
	.balign	4
3:
	.endm
_start:	bl	v_init
	bl	mmu_on
	mov	x0, #0
	adr	x1, data
	ldr	x2, =0x0060000000000787		// the kernel's to read, attribute 1
	orr	x1, x1, x2
	bl	put
	mov	x21, #0xffff000000000000
	adr	x20, data
	T "msr dit, #1", ".inst 0xd503415f"
	T "msr ssbs, #1", ".inst 0xd503413f"
	T "ldlar", ".inst 0xc8df7e82"		// ldlar x2, [x20]
	T "stllr", ".inst 0xc89f7e82"		// stllr x2, [x20]
	T "dc ivac, read-only", "dc ivac, x21"
	b	finish
show:	mov	x19, x30
	adr	x25, seen
	ldr	x0, [x25]
	cmn	x0, #1
	b.eq	1f
	ldr	x0, [x25, #8]
	bl	hex
	mov	x0, #-1
	str	x0, [x25]
	b	2f
1:	adr	x0, 3f
	bl	say
2:	bl	nl
	ret	x19
3:	.asciz	" none"
	.balign	4
	.ltorg
	.balign	4096
data:	.skip	4096
