# The serial line receives (doc/asm/KERNEL-EMU-SURVEY.md §8), asked by polling: a typed line sent back, then the buffer of 16 and of 1, its flags, and when the
# interrupts of receiving rise and go. The verdict is the manual's (Arm DDI 0183), and of what it leaves open this machine's: the line is so fast that
# what is typed is there as soon as there is room, and what has no room waits outside.
# with: lib/virt.s
# section-start: .text=0x40200000
# run: --type Typed\x20by\x20hand.\r0123456789abcdefghijklmnopqrstuv --after ready:
# stdout: "ready: 0000000000000010\n"
# stdout: "switched on 0000000000000040\n"
# stdout: "Typed by hand.\n"
# stdout: "full 0000000000000040 0000000000000050\n"
# stdout: "cleared 0000000000000000 0000000000000030 0000000000000050\n"
# stdout: "read down 0000000000000050 0000000000000039 0000000000000040 0000000000000067 0000000000000000 0000000000000010\n"
# stdout: "one by one 0000000000000040 0000000000000050 0000000000000068 0000000000000050\n"
# stdout: "masked 0000000000000000 0000000000000000 0000000000000010 0000000000000001\n"
# stdout: "another level 0000000000000050 0000000000000069 0000000000000040\n"
# stdout: "jklmnopqrstuv 0000000000000010\n"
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
	.macro	reg offset			// the receiving bits of a register: UARTFR's RXFE and RXFF, or RX and RT of the interrupts
	ldr	w0, [x27, #\offset]
	mov	w1, #0x50
	and	w0, w0, w1
	bl	hex
	.endm
	.macro	put offset, value
	mov	w0, #\value
	str	w0, [x27, #\offset]
	.endm
	.set	DR, 0
	.set	FR, 0x18
	.set	LCRH, 0x2c
	.set	CR, 0x30
	.set	IFLS, 0x34
	.set	IMSC, 0x38
	.set	RIS, 0x3c
	.set	MIS, 0x40
	.set	ICR, 0x44
_start:	bl	v_init
	mov	x25, #0x08000000
	mov	x27, #0x09000000
	line	"ready:"			// typed from here on, and nothing is taken: the line is off
	reg	FR
	bl	nl
	put	LCRH, 0x70			// 8 bits, the buffers on
	put	IFLS, 0x12			// at the half
	put	CR, 0x301
	line	"switched on"
	reg	FR
	bl	nl
1:	ldr	w1, [x27, #FR]			// the echo, to the carriage return
	tbnz	w1, #4, 1b
	ldr	w1, [x27, #DR]
	cmp	w1, #13
	b.eq	2f
	str	w1, [x27, #DR]
	b	1b
2:	bl	nl

	line	"full"
	reg	FR
	reg	RIS
	bl	nl
	line	"cleared"			// then a byte read, for which another comes
	put	ICR, 0x50
	reg	RIS
	ldr	w0, [x27, #DR]
	bl	hex
	reg	RIS
	bl	nl
	line	"read down"			// nothing comes: 16 to 8, which is the level, to 7, to none
	put	CR, 0x101
	mov	w2, #8
	bl	some
	reg	RIS
	mov	w2, #1
	bl	some
	mov	w0, w3
	bl	hex
	reg	RIS
	mov	w2, #7
	bl	some
	mov	w0, w3
	bl	hex
	reg	RIS
	reg	FR
	bl	nl
	line	"one by one"			// the buffers off: one byte is full
	put	LCRH, 0x60
	put	CR, 0x301
	reg	FR
	reg	RIS
	ldr	w0, [x27, #DR]
	bl	hex
	reg	RIS
	bl	nl
	line	"masked"			// what the interrupt controller sees, 33
	put	IMSC, 0
	reg	MIS
	bl	seen33
	put	IMSC, 0x10
	reg	MIS
	bl	seen33
	put	IMSC, 0
	bl	nl
	line	"another level"			// seven eighths, 14: that many are left
	put	CR, 0x101
	put	LCRH, 0x70
	put	ICR, 0x50
	put	IFLS, 0x22
	put	CR, 0x301
	reg	RIS
	ldr	w0, [x27, #DR]
	bl	hex
	reg	RIS
	bl	nl
3:	ldr	w1, [x27, #FR]
	tbnz	w1, #4, 4f
	ldr	w1, [x27, #DR]
	str	w1, [x27, #DR]
	b	3b
4:	reg	FR
	bl	nl
	b	finish

some:	ldr	w3, [x27, #DR]			// w2 bytes read, the last in w3
	subs	w2, w2, #1
	b.ne	some
	ret

seen33:	ldr	w0, [x25, #0x204]
	ubfx	w0, w0, #1, #1
	b	hex
