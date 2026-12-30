# The time of a refused instruction (doc/asm/KERNEL-EMU-SURVEY.md §8): the counter goes on by one for each instruction executed. Each kind 256 times,
# the handler's way the same for all: by how many instructions one of them is dearer than a system call.
# with: lib/virt.s lib/mmu.s
# section-start: .text=0x40200000
# stdout: "call 0000000000000000\n"
# stdout: "break 0000000000000000\n"
# stdout: "undefined 0000000000000000\n"
# stdout: "refused register 0000000000000000\n"
# stdout: "load ffffffffffffffff\n"
# stdout: "store ffffffffffffffff\n"
# stdout: "pair ffffffffffffffff\n"
# stdout: "unaligned ffffffffffffffff\n"
# stdout: "fetch 0000000000000000\n"
# stdout: "odd fetch 0000000000000000\n"
# stdout: "translation asked ffffffffffffffe4\n"
# stdout: "end\n"
	.globl	_start
	.text
	.macro	cost name, insn
	adr	x0, 7f
	bl	say
	mov	x20, #256
	isb
	mrs	x21, cntvct_el0
6:	adr	x9, 8f
	adr	x10, resume
	str	x9, [x10]
	\insn
8:	subs	x20, x20, #1
	b.ne	6b
	mrs	x22, cntvct_el0
	sub	x22, x22, x21
	b	9f
7:	.asciz	"\name"
	.balign	4
9:	.ifc	"\name","call"
	mov	x23, x22
	.endif
	sub	x0, x22, x23
	add	x0, x0, #8
	asr	x0, x0, #4
	bl	hex
	bl	nl
	.endm
_start:	bl	v_init
	bl	mmu_on
	ldr	x28, =0xffff000000000000
	adr	x1, _start			// page 1 read only, pages 2 on absent
	and	x1, x1, #0xfffffffffffff000
	ldr	x2, =0x0060000000000787
	orr	x1, x1, x2
	mov	x0, #1
	bl	put
	add	x27, x28, #0x1000
	add	x26, x28, #0x2000
	add	x25, x27, #2
	mov	x24, sp
	cost	"call", "svc #0"
	cost	"break", "brk #1"
	cost	"undefined", ".word 0"
	cost	"refused register", ".word 0xd500419f"
	cost	"load", "ldr x0, [x26]"
	cost	"store", "str x0, [x27]"
	cost	"pair", "ldp x0, x1, [x26, #-8]"
	cost	"unaligned", "ldxr x0, [x25]"
	cost	"fetch", "br x26"
	cost	"odd fetch", "br x25"
	cost	"translation asked", "at s1e1r, x26"
	b	finish
