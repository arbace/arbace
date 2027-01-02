# Places for virtio-mmio devices (doc/asm/KERNEL-EMU-SURVEY.md §8): their nodes in the device tree, two in one page and one of a page; each one's registers by the
# offset in it; its interrupt, a level, raised and taken back inside a store. The devices are the check's own (fault.ae's readSlots): of
# virtio-mmio they have where three registers stand, 0x50 to notify, 0x60 the interrupt's status and 0x64 to acknowledge it, and no more: no magic number at 0,
# no queues, and any store at 0x50 raises the interrupt.
# with: lib/virt.s
# section-start: .text=0x40200000
# run: --slots 0xa000000,0x200,48:0xa000200,0x200,49:0xa001000,0x1000,79
# stdout: "node virtio_mmio@a000000\n"
# stdout: " 000000000000000c 0000000076697274 00000000696f2c6d 000000006d696f00\n"
# stdout: " 0000000000000010 0000000000000000 000000000a000000 0000000000000000 0000000000000200\n"
# stdout: " 000000000000000c 0000000000000000 0000000000000010 0000000000000004\n"
# stdout: " 0000000000000000\n"
# stdout: "node virtio_mmio@a000200\n"
# stdout: " 000000000000000c 0000000076697274 00000000696f2c6d 000000006d696f00\n"
# stdout: " 0000000000000010 0000000000000000 000000000a000200 0000000000000000 0000000000000200\n"
# stdout: " 000000000000000c 0000000000000000 0000000000000011 0000000000000004\n"
# stdout: " 0000000000000000\n"
# stdout: "node virtio_mmio@a001000\n"
# stdout: " 000000000000000c 0000000076697274 00000000696f2c6d 000000006d696f00\n"
# stdout: " 0000000000000010 0000000000000000 000000000a001000 0000000000000000 0000000000001000\n"
# stdout: " 000000000000000c 0000000000000000 000000000000002f 0000000000000004\n"
# stdout: " 0000000000000000\n"
# stdout: "first 0000000000000001 0000000000000000 0000000000001234 0000000000000000\n"
# stdout: "second 0000000000000002 0000000000000000 0000000000001234 0000000000000000\n"
# stdout: "third 0000000000000003 0000000000000000 0000000000001234 0000000000000000\n"
# stdout: "interrupts 0000000000000031 0000000000000001 0000000000000000 000000000000004f 0000000000000001 0000000000000000 00000000000003ff\n"
# stdout: "end\n"
	.globl	_start
	.text
	.macro	line name
	adr	x0, 7f
	bl	say
	b	9f
7:	.asciz	"\name"
	.balign	4
9:
	.endm
	.macro	ask address			// which it is; its word before and after a store; a place where it has nothing
	ldr	x4, =\address
	ldr	w0, [x4]
	bl	hex
	ldr	w0, [x4, #4]
	bl	hex
	mov	w0, #0x1234
	str	w0, [x4, #4]
	ldr	w0, [x4, #4]
	bl	hex
	ldr	w0, [x4, #0x104]
	bl	hex
	bl	nl
	.endm
	.macro	give reg
	mov	w0, \reg
	bl	hex
	.endm
	// x19 where the walk through the tree is, x20 its end, x25 the distributor, x26 the processor's interface
_start:	mov	x19, x0
	bl	v_init
	ldr	w1, [x19, #4]			// the tree's length; its words are big-endian
	rev	w1, w1
	add	x20, x19, x1
	mov	x25, #0x08000000
	add	x26, x25, #0x10000
	ldr	w21, =0x76697274		// "virt", "io_m"
	ldr	w22, =0x696f5f6d
1:	add	x19, x19, #4			// a node's beginning (1), whose name begins so
	cmp	x19, x20
	b.hs	5f
	ldr	w1, [x19]
	rev	w1, w1
	cmp	w1, #1
	b.ne	1b
	ldp	w1, w2, [x19, #4]
	rev	w1, w1
	rev	w2, w2
	cmp	w1, w21
	b.ne	1b
	cmp	w2, w22
	b.ne	1b
	line	"node "
	add	x0, x19, #4
	bl	say
	bl	nl
	add	x19, x19, #24			// behind the name, 19 letters and a 0, a property a line: its length, its words
2:	ldr	w1, [x19], #4
	rev	w1, w1
	cmp	w1, #3
	b.ne	6f
	ldr	w23, [x19], #8
	rev	w23, w23
	give	w23
3:	cbz	w23, 4f
	ldr	w0, [x19], #4
	rev	w0, w0
	bl	hex
	sub	w23, w23, #4
	b	3b
4:	bl	nl
	b	2b
6:	sub	x19, x19, #4
	b	1b
5:	line	"first"
	ask	0x0a000000
	line	"second"
	ask	0x0a000200
	line	"third"
	ask	0x0a001000

	line	"interrupts"			// 49 and 79: seen, and taken back, by the controller's register and the device's
	mov	w0, #1
	str	w0, [x25]
	str	w0, [x26]
	mov	w0, #0xf0
	str	w0, [x26, #4]
	ldr	w0, =0x8000			// 79
	str	w0, [x25, #0x108]
	ldr	w0, =0x20000			// 49
	str	w0, [x25, #0x104]
	ldr	x4, =0x0a000200
	bl	ring
	ldr	x4, =0x0a001000
	bl	ring
	ldr	w0, [x26, #12]
	bl	hex
	bl	nl
	b	finish

ring:	mov	x24, x30			// the interrupt of the device at x4: its number, the device's word of it, that word when it is taken back
	str	w4, [x4, #0x50]
	ldr	w5, [x26, #12]
	give	w5
	ldr	w0, [x4, #0x60]
	bl	hex
	str	wzr, [x4, #0x64]
	ldr	w0, [x4, #0x60]
	bl	hex
	str	w5, [x26, #16]
	ret	x24
