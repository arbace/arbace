# Translation (doc/asm/KERNEL-EMU-SURVEY.md §8): what each refused access tells, by level, direction and address; the flags' faults; pages, blocks and the
# tables' own limits; an access across two pages; a program's loads (ldtr, sttr); the translation asked for (at); a mapping changed.
# with: lib/virt.s lib/mmu.s
# section-start: .text=0x40200000
# stdout: "same memory 1122334455667788\n"
# stdout: "read only read 0000000000000101\n"
# stdout: "read only written 0000000000000004 000000009600004f 00000000800003c5 ffff000000001008\n"
# stdout: "byte written 0000000000000004 000000009600004f 00000000800003c5 ffff000000001fff\n"
# stdout: "pair written 0000000000000004 000000009600004f 00000000800003c5 ffff000000001010\n"
# stdout: "pushed 0000000000000004 000000009600004f 00000000800003c5 ffff000000001020\n"
# stdout: "the address stays ffff000000001000\n"
# stdout: "absent read 0000000000000004 0000000096000007 00000000800003c5 ffff000000002008\n"
# stdout: "absent written 0000000000000004 0000000096000047 00000000800003c5 ffff000000002008\n"
# stdout: "level 2 0000000000000004 0000000096000006 00000000800003c5 ffff000000200000\n"
# stdout: "level 1 0000000000000004 0000000096000005 00000000800003c5 ffff000040000000\n"
# stdout: "level 0 0000000000000004 0000000096000004 00000000800003c5 ffff008000000000\n"
# stdout: "between the halves 0000000000000004 0000000096000004 00000000800003c5 0001000000000000\n"
# stdout: "the lower half 0000000000000004 0000000096000041 00000000800003c5 0000000100000018\n"
# stdout: "not accessed 0000000000000004 000000009600000b 00000000800003c5 ffff000000003000\n"
# stdout: "accessed 1122334455667788\n"
# stdout: "across, absent 0000000000000004 0000000096000007 00000000800003c5 ffff000000002000\n"
# stdout: "across, read only 0000000000000004 000000009600004f 00000000800003c5 ffff000000001000\n"
# stdout: "nothing written 00000000d503201f\n"
# stdout: "pair across 0000000000000004 000000009600004f 00000000800003c5 ffff000000001000\n"
# stdout: "nor there d503201fd503201f\n"
# stdout: "ldtr, a program's page 0000000000000101\n"
# stdout: "sttr, the same memory 0000000000000077\n"
# stdout: "ldtr, the kernel's page 0000000000000004 000000009600000f 00000000800003c5 ffff000000000000\n"
# stdout: "sttr, the kernel's page 0000000000000004 000000009600004f 00000000800003c5 ffff000000000000\n"
# stdout: "sttr, read only 0000000000000004 000000009600004f 00000000800003c5 ffff000000005000\n"
# stdout: "executed 000000000000002a\n"
# stdout: "not executable 0000000000000004 000000008600000f 00000000800003c5 ffff000000007000\n"
# stdout: "a program's code 0000000000000004 000000008600000f 00000000800003c5 ffff000000008000\n"
# stdout: "absent code 0000000000000004 0000000086000007 00000000800003c5 ffff000000002000\n"
# stdout: "at s1e1r 0000000000000000\n"
# stdout: "at s1e1w 000000000000081f\n"
# stdout: "at s1e0r 000000000000081f\n"
# stdout: "at, absent 000000000000080f\n"
# stdout: "at s1e0w 0000000000000000\n"
# stdout: "moved 0000000000000101\n"
# stdout: "block 0000000000000101\n"
# stdout: "block written 0000000000000004 000000009600004e 00000000800003c5 ffff000000202008\n"
# stdout: "by the table 0000000000000101\n"
# stdout: "by the table, written 0000000000000004 000000009600004f 00000000800003c5 ffff000000400008\n"
# stdout: "by the table, a program 0000000000000004 000000009600000f 00000000800003c5 ffff000000404000\n"
# stdout: "too wide 0000000000000004 0000000096000003 00000000800003c5 ffff000000009000\n"
# stdout: "too wide, a table's 0000000000000004 0000000096000000 00000000800003c5 ffff008000000000\n"
# stdout: "before the block 0000000000000107\n"
# stdout: "cleared 0000000000000000\n"
# stdout: "dc zva, read only 0000000000000004 000000009600004f 00000000800003c5 ffff000000001000\n"
# stdout: "end\n"
	.globl	_start
	.text
	.macro	try name, insn			// the instruction's fault, or none (seen empty, -1)
	adr	x0, 7f
	bl	say
	adr	x9, 8f
	adr	x10, resume
	str	x9, [x10]
	\insn
8:	adr	x10, resume
	str	xzr, [x10]
	bl	note
	b	9f
7:	.asciz	"\name"
	.balign	4
9:
	.endm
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
	.macro	entry n, label, bits		// page n of the table at the label's frame
	adr	x1, \label
	ldr	x2, =\bits
	orr	x1, x1, x2
	mov	x0, #\n
	bl	put
	.endm
	RW = 0x0060000000000707
	RO = 0x0060000000000787
	OLD = 0x0060000000000307		// no access flag
	URW = 0x0060000000000747
	URO = 0x00600000000007c7
	FAR = 0x0060200000000707
	KX = 0x0040000000000787			// the kernel's to execute
	UWX = 0x0000000000000747		// a program's to write and to execute: never the kernel's to execute
_start:	bl	v_init
	bl	mmu_on
	mov	x19, #0xffff000000000000
	entry	0, f0, RW
	entry	1, f1, RO
	entry	3, f0, OLD
	entry	4, f1, URW
	entry	5, f1, URO
	entry	6, fx, KX
	entry	7, fx, RO
	entry	8, fx, UWX
	ldr	x3, =0x1122334455667788
	str	x3, [x19]
	adr	x4, f0
	ldr	x5, [x4]
	show	"same memory", x5
	add	x20, x19, #0x1000
	ldr	x5, [x20, #8]
	show	"read only read", x5
	try	"read only written", "str x3, [x20, #8]"
	try	"byte written", "strb w3, [x20, #0xfff]"
	try	"pair written", "stp x3, x3, [x20, #16]"
	try	"pushed", "str x3, [x20, #32]!"
	show	"the address stays", x20
	try	"absent read", "ldr x5, [x19, #0x2008]"
	try	"absent written", "str x5, [x19, #0x2008]"
	mov	x21, #0x200000
	add	x21, x21, x19
	try	"level 2", "ldrb w5, [x21]"
	mov	x21, #0x40000000
	add	x21, x21, x19
	try	"level 1", "ldrb w5, [x21]"
	mov	x21, #0x8000000000
	add	x21, x21, x19
	try	"level 0", "ldrb w5, [x21]"
	mov	x21, #0x0001000000000000
	try	"between the halves", "ldrb w5, [x21]"
	mov	x21, #0x100000000
	try	"the lower half", "str xzr, [x21, #24]"

	add	x21, x19, #0x3000		// the access flag: noted by the fault, then given by the kernel
	try	"not accessed", "ldr x5, [x21]"
	entry	3, f0, RW
	ldr	x5, [x21]
	show	"accessed", x5

	add	x21, x19, #0x2000		// across two pages
	try	"across, absent", "ldur x5, [x21, #-4]"
	add	x21, x19, #0x1000
	try	"across, read only", "stur x3, [x21, #-4]"
	ldur	w5, [x21, #-4]
	show	"nothing written", x5
	try	"pair across", "stp x3, x3, [x21, #-8]"
	ldur	x5, [x21, #-8]
	show	"nor there", x5

	add	x21, x19, #0x4000		// the kernel as a program
	ldtr	x5, [x21, #8]
	show	"ldtr, a program's page", x5
	mov	x5, #0x77
	sttr	x5, [x21, #16]
	ldr	x5, [x20, #16]
	show	"sttr, the same memory", x5
	try	"ldtr, the kernel's page", "ldtr x5, [x19]"
	try	"sttr, the kernel's page", "sttr x5, [x19]"
	add	x21, x19, #0x5000
	try	"sttr, read only", "sttr x5, [x21]"

	add	x21, x19, #0x6000		// execution
	blr	x21
	show	"executed", x0
	add	x21, x19, #0x7000
	try	"not executable", "blr x21"
	add	x21, x19, #0x8000
	try	"a program's code", "blr x21"
	add	x21, x19, #0x2000
	try	"absent code", "blr x21"

	add	x21, x19, #0x1000		// asked for: PAR_EL1, its memory type left out
	adr	x22, f1
	at	s1e1r, x21
	isb
	mrs	x5, par_el1
	and	x6, x5, #1
	and	x5, x5, #0xfffffffff000
	orr	x5, x5, x6
	eor	x5, x5, x22
	show	"at s1e1r", x5
	at	s1e1w, x21
	isb
	mrs	x5, par_el1
	show	"at s1e1w", x5
	at	s1e0r, x21
	isb
	mrs	x5, par_el1
	show	"at s1e0r", x5
	add	x21, x19, #0x2000
	at	s1e1r, x21
	isb
	mrs	x5, par_el1
	show	"at, absent", x5
	add	x21, x19, #0x4000
	at	s1e0w, x21
	isb
	mrs	x5, par_el1
	and	x6, x5, #1
	and	x5, x5, #0xfffffffff000
	orr	x5, x5, x6
	eor	x5, x5, x22
	show	"at s1e0w", x5

	entry	0, f1, RW			// a page elsewhere
	ldr	x5, [x19, #8]
	show	"moved", x5
	adr	x1, l2				// a block of 2 MiB: the image's own, read only through its descriptor
	adr	x2, _start
	and	x2, x2, #0xffffffffffe00000
	ldr	x3, =0x0060000000000785
	orr	x2, x2, x3
	str	x2, [x1, #8]
	adr	x2, ptes			// and the same table of pages again, by a table's limits: read only, no program's
	ldr	x3, =0x6000000000000003
	orr	x2, x2, x3
	str	x2, [x1, #16]
	dsb	ishst
	tlbi	vmalle1
	dsb	ish
	isb
	mov	x21, #0x200000
	add	x21, x21, x19
	adr	x4, f1
	and	x4, x4, #0x1fffff
	add	x21, x21, x4
	ldr	x5, [x21, #8]
	show	"block", x5
	try	"block written", "str x5, [x21, #8]"
	mov	x21, #0x400000
	add	x21, x21, x19
	ldr	x5, [x21, #8]
	show	"by the table", x5
	try	"by the table, written", "str x5, [x21, #8]"
	mov	x4, #0x4000
	add	x21, x21, x4
	try	"by the table, a program", "ldtr x5, [x21]"

	entry	9, f1, FAR			// a descriptor whose address is wider than the processor's
	add	x21, x19, #0x9000
	try	"too wide", "ldr x5, [x21]"
	adr	x1, l0high
	ldr	x2, =0x0000200000000003
	str	x2, [x1, #8]
	dsb	ishst
	tlbi	vmalle1
	dsb	ish
	isb
	mov	x21, #0x8000000000
	add	x21, x21, x19
	try	"too wide, a table's", "ldr x5, [x21]"
	dc	civac, x19
	add	x21, x19, #0x48
	dc	zva, x21
	ldp	x4, x5, [x19, #0x38]
	show	"before the block", x4
	show	"cleared", x5
	add	x21, x19, #0x1000
	try	"dc zva, read only", "dc zva, x21"
	b	finish

	.ltorg
	.balign	4096
f0:	.quad	0
	.balign	4096
f1:	.quad	0x100, 0x101, 0x102, 0x103, 0x104, 0x105, 0x106, 0x107
	.quad	0x108, 0x109
	.balign	4096
fx:	mov	x0, #0x2a
	ret
	.balign	4096
