# A branch to a tagged address, tags ignored (TCR_EL1.TBI0): the address the instruction behind has, by adr, and the link of a call there.
# The stdout line is a processor's: the same instructions run in a program on an arm64 machine (native.s) leave no tag in either.
# (doc/asm/KERNEL-EMU-SURVEY.md §8)
# with: lib/virt.s lib/mmu.s
# section-start: .text=0x40200000
# stdout: "adr 0000000000000000\n"
# stdout: "link 0000000000000000\n"
# stdout: "elr 0000000000000000\n"
# stdout: "end\n"
	.globl	_start
	.text
_start:	bl	v_init
	bl	mmu_on
	mrs	x9, tcr_el1
	orr	x9, x9, #(1<<37)
	msr	tcr_el1, x9
	isb
	adr	x1, 1f
	movk	x1, #0x5a00, lsl #48
	br	x1
1:	adr	x21, .
	bl	2f
2:	mov	x22, x30
	brk	#1
	adr	x9, 3f				// back to the address without the tag
	and	x9, x9, #0x00ffffffffffffff
	br	x9
3:	adr	x9, seen
	ldr	x23, [x9, #32]			// ELR of the brk
	adr	x0, t1
	bl	say
	lsr	x0, x21, #56
	bl	hex
	bl	nl
	adr	x0, t2
	bl	say
	lsr	x0, x22, #56
	bl	hex
	bl	nl
	adr	x0, t3
	bl	say
	lsr	x0, x23, #56
	bl	hex
	bl	nl
	b	finish
t1:	.asciz	"adr"
t2:	.asciz	"link"
t3:	.asciz	"elr"
