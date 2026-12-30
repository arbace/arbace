# Exceptions at EL1 (doc/asm/KERNEL-EMU-SURVEY.md §8): the vector, the syndrome and the state each leaves, and the state a return gives back.
# with: lib/virt.s
# section-start: .text=0x40200000
# stdout: "reset 0000000000000004 00000000000003c0 0000000000000001\n"
# stdout: "brk 0000000000000004 00000000f2000007 00000000800003c5\n"
# stdout: "svc 0000000000000004 0000000056000123 00000000200003c5\n"
# stdout: "undefined 0000000000000004 0000000002000000 00000000800003c5\n"
# stdout: "hlt 0000000000000004 0000000002000000 00000000800003c5\n"
# stdout: "pan 0000000000000004 0000000002000000 00000000800003c5\n"
# stdout: "pc 0000000000000004 000000008a000000 00000000800003c5 0000000040200002\n"
# stdout: "exclusive 0000000000000004 0000000096000021 00000000800003c5 00000000402002ec\n"
# stdout: "fp 0000000000000004 000000001fe00000 00000000800003c5\n"
# stdout: "vector 0000000000000004 000000001fe00000 00000000800003c5\n"
# stdout: "1+1 4000000000000000\n"
# stdout: "flags 00000000000003c0 0000000000000001 0000000090000000 0000000000000280 0000000000000004 00000000f2000000 0000000090000285\n"
# stdout: "sp_el0 0000000000000000 0000000000000000 0000000000000000 0000000000000000 00000000f2000001 00000000200003c4\n"
# stdout: "eret 0000000060000000 0000000000000340 0000000000000001\n"
# stdout: "sctlr, a tag's bit 0000000000000000\n"
# stdout: "end\n"
	.globl	_start
	.text
_start:	mrs	x20, daif
	bl	v_init
	adr	x0, m_reset			// the state at the start
	bl	say
	mrs	x0, currentel
	bl	hex
	mov	x0, x20
	bl	hex
	mrs	x0, spsel
	bl	hex
	bl	nl

	adr	x0, m_brk
	bl	say
	brk	#7
	bl	note
	adr	x0, m_svc			// a system call at EL1: it goes on behind the instruction
	bl	say
	svc	#0x123
	bl	note
	adr	x21, 1f
	bl	skip
	adr	x0, m_udf
	bl	say
	.word	0
1:	bl	note
	adr	x21, 1f
	bl	skip
	adr	x0, m_hlt			// no debugger
	bl	say
	hlt	#5
1:	bl	note
	adr	x21, 1f
	bl	skip
	adr	x0, m_pan			// the Cortex-A53 has no PAN
	bl	say
	.word	0xd500419f			// msr pan, #1
1:	bl	note

	adr	x21, 1f				// a jump to an address between two instructions
	bl	skip
	adr	x0, m_pc
	bl	say
	adr	x1, _start
	add	x1, x1, #2
	br	x1
1:	bl	note
	adr	x21, 1f				// an exclusive load over 16 bytes' boundary
	bl	skip
	adr	x0, m_excl
	bl	say
	adr	x1, words
	add	x1, x1, #12
	ldxr	x2, [x1]
1:	bl	note

	adr	x21, 1f				// the floating-point unit, not given and given
	bl	skip
	adr	x0, m_fp
	bl	say
	fmov	d0, #1.0
1:	bl	note
	adr	x21, 1f
	bl	skip
	adr	x0, m_vec
	bl	say
	adr	x1, words
	ldr	q0, [x1]
1:	bl	note
	mov	x0, #3 << 20
	msr	cpacr_el1, x0
	isb
	fmov	d0, #1.0
	fadd	d0, d0, d0
	adr	x0, m_two
	bl	say
	fmov	x0, d0
	bl	hex
	bl	nl

	adr	x0, m_flags			// what a handler finds, and what a return gives back
	bl	say
	adr	x1, hook
	adr	x2, inside
	str	x2, [x1]
	msr	daifclr, #5			// A and F open, D and I masked
	mov	x2, #0x90000000
	msr	nzcv, x2
	brk	#0
	mrs	x3, nzcv
	mrs	x4, daif
	adr	x1, hook
	str	xzr, [x1]
	mov	x0, x3
	bl	hex
	mov	x0, x4
	bl	hex
	bl	note
	msr	daifset, #15

	adr	x0, m_sp0			// the same with SP_EL0 for a stack: another group of vectors, SP_EL1 for the handler
	bl	say
	mov	x19, sp
	adr	x1, stack0
	msr	sp_el0, x1
	msr	spsel, #0
	brk	#1
	mrs	x0, spsel
	mov	x1, sp
	msr	spsel, #1
	bl	hex
	adr	x2, stack0
	sub	x0, x1, x2
	bl	hex
	mov	x1, sp
	sub	x0, x1, x19
	bl	hex
	bl	note

	adr	x0, m_eret			// a return to where and what the kernel says
	bl	say
	adr	x1, 1f
	msr	elr_el1, x1
	ldr	x1, =0x60000345			// EL1h, Z and C, D A F masked
	msr	spsr_el1, x1
	adr	x1, words
	ldxr	x2, [x1]
	eret
	.word	0
1:	mrs	x3, nzcv
	mrs	x4, daif
	stxr	w5, x2, [x1]			// a return ends the exclusive hold
	mov	x0, x3
	bl	hex
	mov	x0, x4
	bl	hex
	mov	w0, w5
	bl	hex
	bl	nl

	adr	x0, m_tags			// the Cortex-A53 has no memory tags: SCTLR_EL1.ITFSB stays 0
	bl	say
	mrs	x0, sctlr_el1
	orr	x0, x0, #0x2000000000
	msr	sctlr_el1, x0
	isb
	mrs	x0, sctlr_el1
	and	x0, x0, #0x2000000000
	bl	hex
	bl	nl
	b	finish
m_tags:	.asciz	"sctlr, a tag's bit"
	.balign	4

skip:	adr	x9, resume			// the next exception goes on at x21
	str	x21, [x9]
	ret

inside:	mov	x2, x30
	mrs	x0, daif
	bl	hex
	mrs	x0, spsel
	bl	hex
	mov	x30, x2
	ret

	.ltorg
m_reset: .asciz "reset"
m_brk:	.asciz	"brk"
m_svc:	.asciz	"svc"
m_udf:	.asciz	"undefined"
m_hlt:	.asciz	"hlt"
m_pan:	.asciz	"pan"
m_pc:	.asciz	"pc"
m_excl:	.asciz	"exclusive"
m_fp:	.asciz	"fp"
m_vec:	.asciz	"vector"
m_two:	.asciz	"1+1"
m_flags: .asciz	"flags"
m_sp0:	.asciz	"sp_el0"
m_eret:	.asciz	"eret"
	.balign	16
words:	.quad	1, 2, 3, 4
	.space	1024
stack0:
