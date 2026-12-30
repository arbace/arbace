# Accesses that aren't aligned (doc/asm/KERNEL-EMU-SURVEY.md §8): refused where the memory is a device's, which with translation off all of it is, and wherever
# SCTLR_EL1.A asks it; memory proper takes them, but for the exclusives and the acquiring ones on this processor. A line: ESR and FAR, or none.
# The lines are the manual's (from memory, DDI 0487: alignment support; the effects of translation off; SCTLR_EL1.A; DC ZVA), not established on a processor. QEMU 11.1.4's
# Cortex-A53 says the same but for three kinds, where it raises nothing: dc zva to a device's memory, translation on or off; ld1 and st1 of words to a device's page; a load
# that runs from memory into a device's page. An exclusive to a device's memory that is aligned is left to the implementation, and passes here (no line).
# with: lib/virt.s lib/mmu.s
# section-start: .text=0x40200000
# section-start: .data=0x40210000
# stdout: "off, a load at +1 0000000096000021 0000000040210001\n"
# stdout: "off, a store at +4 0000000096000061 0000000040210004\n"
# stdout: "off, two bytes at +1 0000000096000021 0000000040210001\n"
# stdout: "off, one byte at +1 none\n"
# stdout: "off, a word at +4 none\n"
# stdout: "off, a pair of words at +4 none\n"
# stdout: "off, a pair at +4 0000000096000021 0000000040210004\n"
# stdout: "off, a pair stored at +4 0000000096000061 0000000040210004\n"
# stdout: "off, 16 bytes at +8 0000000096000021 0000000040210008\n"
# stdout: "off, 16 bytes stored at +8 0000000096000061 0000000040210008\n"
# stdout: "off, bytes of a vector at +1 none\n"
# stdout: "off, words of a vector at +1 0000000096000021 0000000040210001\n"
# stdout: "off, words of a vector stored at +1 0000000096000061 0000000040210001\n"
# stdout: "off, an exclusive load at +4 0000000096000021 0000000040210004\n"
# stdout: "off, an acquiring load at +4 0000000096000021 0000000040210004\n"
# stdout: "off, a block of zeros 0000000096000061 0000000040210000\n"
# stdout: "memory, a load at +1 none\n"
# stdout: "memory, a store at +4 none\n"
# stdout: "memory, two bytes at +1 none\n"
# stdout: "memory, one byte at +1 none\n"
# stdout: "memory, a word at +4 none\n"
# stdout: "memory, a pair of words at +4 none\n"
# stdout: "memory, a pair at +4 none\n"
# stdout: "memory, a pair stored at +4 none\n"
# stdout: "memory, 16 bytes at +8 none\n"
# stdout: "memory, 16 bytes stored at +8 none\n"
# stdout: "memory, bytes of a vector at +1 none\n"
# stdout: "memory, words of a vector at +1 none\n"
# stdout: "memory, words of a vector stored at +1 none\n"
# stdout: "memory, an exclusive load at +4 0000000096000021 0000000040210004\n"
# stdout: "memory, an acquiring load at +4 0000000096000021 0000000040210004\n"
# stdout: "memory, a block of zeros none\n"
# stdout: "a device, a load at +1 0000000096000021 ffff000000000001\n"
# stdout: "a device, a store at +4 0000000096000061 ffff000000000004\n"
# stdout: "a device, two bytes at +1 0000000096000021 ffff000000000001\n"
# stdout: "a device, one byte at +1 none\n"
# stdout: "a device, a word at +4 none\n"
# stdout: "a device, a pair of words at +4 none\n"
# stdout: "a device, a pair at +4 0000000096000021 ffff000000000004\n"
# stdout: "a device, a pair stored at +4 0000000096000061 ffff000000000004\n"
# stdout: "a device, 16 bytes at +8 0000000096000021 ffff000000000008\n"
# stdout: "a device, 16 bytes stored at +8 0000000096000061 ffff000000000008\n"
# stdout: "a device, bytes of a vector at +1 none\n"
# stdout: "a device, words of a vector at +1 0000000096000021 ffff000000000001\n"
# stdout: "a device, words of a vector stored at +1 0000000096000061 ffff000000000001\n"
# stdout: "a device, an exclusive load at +4 0000000096000021 ffff000000000004\n"
# stdout: "a device, an acquiring load at +4 0000000096000021 ffff000000000004\n"
# stdout: "a device, a block of zeros 0000000096000061 ffff000000000000\n"
# stdout: "a device, no page 0000000096000007 ffff000000002001\n"
# stdout: "from memory into a device 0000000096000021 ffff000000003ffc\n"
# stdout: "asked for, a load at +1 0000000096000021 0000000040210001\n"
# stdout: "asked for, a store at +4 0000000096000061 0000000040210004\n"
# stdout: "asked for, two bytes at +1 0000000096000021 0000000040210001\n"
# stdout: "asked for, one byte at +1 none\n"
# stdout: "asked for, a word at +4 none\n"
# stdout: "asked for, a pair of words at +4 none\n"
# stdout: "asked for, a pair at +4 0000000096000021 0000000040210004\n"
# stdout: "asked for, a pair stored at +4 0000000096000061 0000000040210004\n"
# stdout: "asked for, 16 bytes at +8 0000000096000021 0000000040210008\n"
# stdout: "asked for, 16 bytes stored at +8 0000000096000061 0000000040210008\n"
# stdout: "asked for, bytes of a vector at +1 none\n"
# stdout: "asked for, words of a vector at +1 0000000096000021 0000000040210001\n"
# stdout: "asked for, words of a vector stored at +1 0000000096000061 0000000040210001\n"
# stdout: "asked for, an exclusive load at +4 0000000096000021 0000000040210004\n"
# stdout: "asked for, an acquiring load at +4 0000000096000021 0000000040210004\n"
# stdout: "asked for, a block of zeros none\n"
# stdout: "end\n"
	.globl	_start
	.text
	.macro	try name, insn
	adr	x0, 7f
	bl	say
	adr	x9, resume
	adr	x10, 8f
	str	x10, [x9]
	\insn
8:	bl	tell
	b	9f
7:	.asciz	"\name"
	.balign	4
9:
	.endm
	.macro	there					// x20 the place, x21 4 behind it, x22 1 behind it
	add	x21, x20, #4
	add	x22, x20, #1
	mov	x4, #4
	.endm
tell:	mov	x19, x30
	adr	x9, seen
	ldr	x0, [x9]
	cmn	x0, #1
	b.eq	1f
	ldr	x0, [x9, #8]
	bl	hex
	adr	x9, seen
	ldr	x0, [x9, #24]
	bl	hex
	b	2f
1:	adr	x0, 3f
	bl	say
2:	bl	nl
	mov	x0, #-1
	adr	x9, seen
	str	x0, [x9]
	adr	x9, resume
	str	xzr, [x9]
	ret	x19
3:	.asciz	" none"
	.balign	4
_start:	bl	v_init
	mov	x9, #0x300000				// the vector registers for all
	msr	cpacr_el1, x9
	isb
	ldr	x20, =data
	there
	try	"off, a load at +1", "ldr x2, [x20, #1]"
	try	"off, a store at +4", "str x2, [x20, x4]"
	try	"off, two bytes at +1", "ldrh w2, [x20, #1]"
	try	"off, one byte at +1", "ldrb w2, [x20, #1]"
	try	"off, a word at +4", "ldr w2, [x20, #4]"
	try	"off, a pair of words at +4", "ldp w2, w3, [x20, #4]"
	try	"off, a pair at +4", "ldp x2, x3, [x21]"
	try	"off, a pair stored at +4", "stp x2, x3, [x21]"
	try	"off, 16 bytes at +8", "ldr q2, [x20, #8]"
	try	"off, 16 bytes stored at +8", "str q2, [x20, #8]"
	try	"off, bytes of a vector at +1", "ld1 {v2.16b}, [x22]"
	try	"off, words of a vector at +1", "ld1 {v2.4s}, [x22]"
	try	"off, words of a vector stored at +1", "st1 {v2.4s}, [x22]"
	try	"off, an exclusive load at +4", "ldxr x2, [x21]"
	try	"off, an acquiring load at +4", "ldar x2, [x21]"
	try	"off, a block of zeros", "dc zva, x20"
	bl	mmu_on
	try	"memory, a load at +1", "ldr x2, [x20, #1]"
	try	"memory, a store at +4", "str x2, [x20, x4]"
	try	"memory, two bytes at +1", "ldrh w2, [x20, #1]"
	try	"memory, one byte at +1", "ldrb w2, [x20, #1]"
	try	"memory, a word at +4", "ldr w2, [x20, #4]"
	try	"memory, a pair of words at +4", "ldp w2, w3, [x20, #4]"
	try	"memory, a pair at +4", "ldp x2, x3, [x21]"
	try	"memory, a pair stored at +4", "stp x2, x3, [x21]"
	try	"memory, 16 bytes at +8", "ldr q2, [x20, #8]"
	try	"memory, 16 bytes stored at +8", "str q2, [x20, #8]"
	try	"memory, bytes of a vector at +1", "ld1 {v2.16b}, [x22]"
	try	"memory, words of a vector at +1", "ld1 {v2.4s}, [x22]"
	try	"memory, words of a vector stored at +1", "st1 {v2.4s}, [x22]"
	try	"memory, an exclusive load at +4", "ldxr x2, [x21]"
	try	"memory, an acquiring load at +4", "ldar x2, [x21]"
	try	"memory, a block of zeros", "dc zva, x20"
	mov	x0, #0
	ldr	x1, =data + 0x0060000000000403		// attribute 0: a device's
	bl	put
	mov	x0, #3
	ldr	x1, =data + 0x0060000000000707		// memory, and a device's page behind it
	bl	put
	mov	x0, #4
	ldr	x1, =data + 0x0060000000000403
	bl	put
	mov	x20, #0xffff000000000000
	there
	add	x23, x20, #0x2000
	try	"a device, a load at +1", "ldr x2, [x20, #1]"
	try	"a device, a store at +4", "str x2, [x20, x4]"
	try	"a device, two bytes at +1", "ldrh w2, [x20, #1]"
	try	"a device, one byte at +1", "ldrb w2, [x20, #1]"
	try	"a device, a word at +4", "ldr w2, [x20, #4]"
	try	"a device, a pair of words at +4", "ldp w2, w3, [x20, #4]"
	try	"a device, a pair at +4", "ldp x2, x3, [x21]"
	try	"a device, a pair stored at +4", "stp x2, x3, [x21]"
	try	"a device, 16 bytes at +8", "ldr q2, [x20, #8]"
	try	"a device, 16 bytes stored at +8", "str q2, [x20, #8]"
	try	"a device, bytes of a vector at +1", "ld1 {v2.16b}, [x22]"
	try	"a device, words of a vector at +1", "ld1 {v2.4s}, [x22]"
	try	"a device, words of a vector stored at +1", "st1 {v2.4s}, [x22]"
	try	"a device, an exclusive load at +4", "ldxr x2, [x21]"
	try	"a device, an acquiring load at +4", "ldar x2, [x21]"
	try	"a device, a block of zeros", "dc zva, x20"
	try	"a device, no page", "ldr x2, [x23, #1]"
	add	x23, x20, #0x3000
	add	x23, x23, #0xffc
	try	"from memory into a device", "ldr x2, [x23]"
	ldr	x20, =data
	there
	mrs	x9, sctlr_el1
	orr	x9, x9, #2
	msr	sctlr_el1, x9
	isb
	try	"asked for, a load at +1", "ldr x2, [x20, #1]"
	try	"asked for, a store at +4", "str x2, [x20, x4]"
	try	"asked for, two bytes at +1", "ldrh w2, [x20, #1]"
	try	"asked for, one byte at +1", "ldrb w2, [x20, #1]"
	try	"asked for, a word at +4", "ldr w2, [x20, #4]"
	try	"asked for, a pair of words at +4", "ldp w2, w3, [x20, #4]"
	try	"asked for, a pair at +4", "ldp x2, x3, [x21]"
	try	"asked for, a pair stored at +4", "stp x2, x3, [x21]"
	try	"asked for, 16 bytes at +8", "ldr q2, [x20, #8]"
	try	"asked for, 16 bytes stored at +8", "str q2, [x20, #8]"
	try	"asked for, bytes of a vector at +1", "ld1 {v2.16b}, [x22]"
	try	"asked for, words of a vector at +1", "ld1 {v2.4s}, [x22]"
	try	"asked for, words of a vector stored at +1", "st1 {v2.4s}, [x22]"
	try	"asked for, an exclusive load at +4", "ldxr x2, [x21]"
	try	"asked for, an acquiring load at +4", "ldar x2, [x21]"
	try	"asked for, a block of zeros", "dc zva, x20"
	mrs	x9, sctlr_el1
	bic	x9, x9, #2
	msr	sctlr_el1, x9
	isb
	b	finish
	.ltorg
	.section .data
	.balign	4096
data:	.skip	4096
