# Code made and changed under way (doc/asm/KERNEL-EMU-SURVEY.md §8): a page written, then made executable; an instruction replaced in place, as a kernel patches
# itself, and through another address of the same page; another page put at an address that was executed; a function over a page's end.
# with: lib/virt.s lib/mmu.s
# section-start: .text=0x40200000
# stdout: " 0000000000000004 000000008600000f 00000000400003c5 ffff000000000000\n"
# stdout: "made executable 000000000000002a\n"
# stdout: "changed 000000000000002b\n"
# stdout: "seen elsewhere 000000000000002b\n"
# stdout: "a hundred times 0000000000001356\n"
# stdout: "another page 0000000000000001\n"
# stdout: "over the end 0000000000000058\n"
# stdout: "in place 000000000000000b\n"
# stdout: "end\n"
	.globl	_start
	.text
	.macro	show name, reg
	mov	x9, \reg
	adr	x0, 7f
	bl	say
	mov	x0, x9
	bl	hex
	bl	nl
	b	9f
7:	.asciz	"\name"
	.balign	4
9:
	.endm
	.macro	entry n, label, bits
	adr	x1, \label
	ldr	x2, =\bits
	orr	x1, x1, x2
	mov	x0, #\n
	bl	put
	.endm
	RW = 0x0060000000000707
	KX = 0x0040000000000787
_start:	bl	v_init
	bl	mmu_on
	mov	x19, #0xffff000000000000
	entry	0, f0, RW
	entry	1, f0, RW
	entry	2, f1, KX
	entry	3, f0, KX
	ldr	w1, =0x52800540			// mov w0, #42
	ldr	w2, =0xd65f03c0			// ret
	stp	w1, w2, [x19]
	adr	x9, 1f				// not yet
	adr	x10, resume
	str	x9, [x10]
	blr	x19
1:	bl	note
	entry	0, f0, KX
	blr	x19
	show	"made executable", x0
	add	x20, x19, #0x1000		// written where it is data, run where it is code
	ldr	w1, =0x52800560			// mov w0, #43
	str	w1, [x20]
	bl	sync
	blr	x19
	show	"changed", x0
	add	x21, x19, #0x3000		// and at a third place
	blr	x21
	show	"seen elsewhere", x0
	mov	x22, #0				// changed in a loop between two calls of it
	mov	x23, #0
2:	ldr	w1, =0x52800000
	orr	w1, w1, w22, lsl #5
	str	w1, [x20]
	bl	sync
	blr	x19
	add	x23, x23, x0
	add	x22, x22, #1
	cmp	x22, #100
	b.ne	2b
	show	"a hundred times", x23
	entry	0, f1, KX			// another page there
	blr	x19
	show	"another page", x0
	ldr	w1, =0x52800ae0			// mov w0, #87, the last word of the page, then the next page's code
	add	x21, x20, #0xffc
	str	w1, [x21]
	bl	sync
	add	x21, x19, #0x3000
	entry	4, f1, KX
	add	x21, x21, #0xffc
	blr	x21
	show	"over the end", x0
	adr	x0, here			// an instruction of the running code
	ldr	w1, =0xd2800160			// mov x0, #11
	str	w1, [x0]
	mov	x20, x0
	bl	sync
	mov	x0, #0
here:	mov	x0, #10
	show	"in place", x0
	b	finish

sync:	dc	cvau, x20
	dsb	ish
	ic	ivau, x20
	dsb	ish
	isb
	ret

	.ltorg
	.balign	4096
f0:	.quad	0
	.balign	4096
f1:	add	x0, x0, #1
	ret
	.balign	4096
