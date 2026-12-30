# Where the reference of the other kernels is no judge (doc/asm/KERNEL-EMU-SURVEY.md §8.3): faults the Arm ARM asks for and QEMU 11.1.4 does not raise, and one
# syndrome it writes otherwise. The verdict is the manual's (DDI 0487, D1.3's stack pointer alignment, the DC instructions, ESR_EL1's ISS for a trapped MSR).
# with: lib/virt.s lib/mmu.s
# section-start: .text=0x40200000
# stdout: "sp 0000000000000000 000000009a000000 00000000400003c4\n"
# stdout: "dc civac, absent 0000000000000004 0000000096000147 00000000200003c5 ffff000000000000\n"
# stdout: "ic ivau, absent 0000000000000004 0000000096000147 00000000800003c5 ffff000000000000\n"
# stdout: "daifset 0000000000000008 00000000620cd3e4 0000000000000000\n"
# stdout: "end\n"
	.globl	_start
	.text
	.macro	past				// the next exception goes on at label 1 behind this
	adr	x1, 1f
	adr	x9, resume
	str	x1, [x9]
	.endm
_start:	bl	v_init
	adr	x0, m_sp			// a stack pointer 8 bytes off, at EL1 with SP_EL0: the handler has SP_EL1
	bl	say
	past
	adr	x1, stack0
	sub	x1, x1, #8
	msr	sp_el0, x1
	msr	spsel, #0
	ldr	x2, [sp]
1:	msr	spsel, #1
	bl	note
	bl	mmu_on
	mov	x21, #0xffff000000000000	// a cache's maintenance needs a translation: a write's fault, marked as maintenance
	adr	x0, m_dc
	bl	say
	past
	dc	civac, x21
1:	bl	note
	adr	x0, m_ic
	bl	say
	past
	ic	ivau, x21
1:	bl	note
	adr	x0, m_daif			// a program's daifset, trapped: Op1 3 and Op2 6 in their places
	bl	say
	adr	x1, program			// the program's page, by a table entry of its own
	ldr	x2, =0x00200000000007c7
	orr	x1, x1, x2
	mov	x0, #0
	bl	put
	mov	x0, #0x8000000000
	msr	elr_el1, x0
	msr	spsr_el1, xzr
	past
	adr	x1, back
	adr	x9, hook
	str	x1, [x9]
	eret
1:	bl	note
	b	finish
back:	mov	x9, #0x3c5			// on from the exception at EL1, not in the program
	msr	spsr_el1, x9
	ret
	.ltorg
m_sp:	.asciz	"sp"
m_dc:	.asciz	"dc civac, absent"
m_ic:	.asciz	"ic ivau, absent"
m_daif:	.asciz	"daifset"
	.balign	16
	.space	64
stack0:	.quad	0
	.balign	4096
program:
	msr	daifset, #2
	.balign	4096
