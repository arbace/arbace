# A program at EL0 (doc/asm/KERNEL-EMU-SURVEY.md §8): entered by eret, its system calls, what it may not do and how each tells the kernel, its pages.
# The program is one page, seen at 0x8000000000; the page behind it is its stack, the next the kernel's, the next to read only, then one not to execute.
# with: lib/virt.s lib/mmu.s
# section-start: .text=0x40200000
# stdout: "entered 0000000000000000\n"
# stdout: " 0000000000000000\n"
# stdout: "currentel 0000000000000008 0000000002000000 0000000080000000\n"
# stdout: "sctlr 0000000000000008 0000000002000000 0000000080000000\n"
# stdout: "vbar 0000000000000008 0000000002000000 0000000080000000\n"
# stdout: "midr 0000000000000008 0000000002000000 0000000080000000\n"
# stdout: "tpidrro written 0000000000000008 0000000002000000 0000000080000000\n"
# stdout: "spsel 0000000000000008 0000000002000000 0000000080000000\n"
# stdout: "eret 0000000000000008 0000000002000000 0000000080000000\n"
# stdout: "hvc 0000000000000008 0000000002000000 0000000080000000\n"
# stdout: "tlbi 0000000000000008 0000000002000000 0000000080000000\n"
# stdout: "dc ivac 0000000000000008 0000000002000000 0000000080000000\n"
# stdout: "daif written 0000000000000008 000000006232d064 0000000080000000\n"
# stdout: "daif 0000000000000008 000000006232d065 0000000080000000\n"
# stdout: "ctr 0000000000000008 000000006232c0a1 0000000080000000\n"
# stdout: "counter 0000000000000008 000000006234f8c1 0000000080000000\n"
# stdout: "frequency 0000000000000008 000000006230f8e1 0000000080000000\n"
# stdout: "timer 0000000000000008 000000006232f866 0000000080000000\n"
# stdout: "dc civac 0000000000000008 000000006212dc9c 0000000080000000\n"
# stdout: "ic ivau 0000000000000008 000000006212dc8a 0000000080000000\n"
# stdout: "dc zva 0000000000000008 000000006212dca8 0000000080000000\n"
# stdout: "wfi 0000000000000008 0000000007e00000 0000000080000000\n"
# stdout: "fp 0000000000000008 000000001fe00000 0000000080000000\n"
# stdout: "brk 0000000000000008 00000000f2000003 0000000080000000\n"
# stdout: "undefined 0000000000000008 0000000002000000 0000000080000000\n"
# stdout: "the kernel's page read 0000000000000008 000000009200000f 0000000080000000 0000008000002000\n"
# stdout: "written 0000000000000008 000000009200004f 0000000080000000 0000008000002008\n"
# stdout: "the kernel's memory 0000000000000008 000000009200000d 0000000080000000 0000000000000000\n"
# stdout: "the upper half 0000000000000008 000000009200000f 0000000080000000 ffff000000002008\n"
# stdout: "its code written 0000000000000008 000000009200004f 0000000080000000 0000008000000000\n"
# stdout: "absent 0000000000000008 0000000092000007 0000000080000000 0000008000004000\n"
# stdout: "the kernel's page executed 0000000000000008 000000008200000f 0000000080000000 0000008000002000\n"
# stdout: "not to execute 0000000000000008 000000008200000f 0000000080000000 0000008000003000\n"
# stdout: "absent, executed 0000000000000008 0000000082000007 0000000080000000 0000008000005000\n"
# stdout: "daif given 0000000000000000\n"
# stdout: " 0000000084448004\n"
# stdout: " 0000000003b9aca0\n"
# stdout: " 4000000000000000\n"
# stdout: " 0000000000000000\n"
# stdout: "end\n"
	.globl	_start
	.text
	.macro	entry n, label, bits
	adr	x1, \label
	ldr	x2, =\bits
	orr	x1, x1, x2
	mov	x0, #\n
	bl	put
	.endm
_start:	bl	v_init
	bl	mmu_on
	entry	0, program, 0x00200000000007c7	// a program's to read and execute
	entry	1, ustack, 0x0060000000000747
	entry	2, ustack, 0x0060000000000707
	entry	3, program, 0x00600000000007c7
	mrs	x0, sctlr_el1			// what a program may do is the kernel's to say: nothing of it now
	ldr	x1, =0x04058200			// UMA, DZE, UCT, nTWI, nTWE, UCI
	bic	x0, x0, x1
	msr	sctlr_el1, x0
	mov	x0, #1 << 20			// the floating-point unit is the kernel's alone
	msr	cpacr_el1, x0
	msr	cntkctl_el1, xzr
	isb
	adr	x0, u_from
	adr	x1, hook
	str	x0, [x1]
	ldr	x0, =0x123456789abcdef0
	msr	tpidr_el0, x0
	msr	tpidrro_el0, x0
	mov	x0, #0x8000000000
	msr	elr_el1, x0
	mov	x1, #0x2000
	add	x0, x0, x1
	msr	sp_el0, x0
	mov	x0, #0x80000000			// EL0, N set, nothing masked
	msr	spsr_el1, x0
	adr	x0, stack1
	mov	sp, x0
	mov	x29, #0
	eret

	// every exception: a system call prints what x1 points at (w8 0), x1 (1), ends the machine (2) or gives what was forbidden (3); another
	// is noted, and the program goes on at x28 or behind the instruction
u_from:	stp	x3, x30, [sp, #-16]!
	mrs	x0, esr_el1
	lsr	x0, x0, #26
	cmp	x0, #0x15
	b.ne	1f
	cbnz	w8, 2f
	adr	x3, program			// the program's string, where the kernel sees it
	and	x1, x1, #0xfff
	add	x0, x3, x1
	bl	say
	b	9f
2:	cmp	w8, #1
	b.ne	3f
	mov	x0, x1
	bl	hex
	bl	nl
	b	9f
3:	cmp	w8, #2
	b.eq	finish
	mrs	x0, sctlr_el1
	ldr	x3, =0x04008200			// UMA, UCT, DZE too by the next, UCI
	orr	x0, x0, x3
	orr	x0, x0, #1 << 14
	msr	sctlr_el1, x0
	mov	x0, #3 << 20
	msr	cpacr_el1, x0
	mov	x0, #3
	msr	cntkctl_el1, x0
	isb
	b	9f
1:	bl	note
	cbnz	x28, 4f
	mrs	x28, elr_el1
	add	x28, x28, #4
4:	adr	x0, resume
	str	x28, [x0]
	mov	x28, #0
9:	mov	x0, #-1
	adr	x3, seen
	str	x0, [x3]
	ldp	x3, x30, [sp], #16
	ret

	.ltorg
	.macro	may name, insn
	adr	x1, 7f
	mov	w8, #0
	svc	#0
	\insn
	b	9f
7:	.asciz	"\name"
	.balign	4
9:
	.endm
	.balign	4096
program:
	may	"entered", "nop"
	mov	w8, #1
	mrs	x1, tpidr_el0
	mrs	x2, tpidrro_el0
	sub	x1, x1, x2
	svc	#77
	stp	x1, x2, [sp, #-16]!
	ldp	x3, x4, [sp], #16
	sub	x1, x4, x2
	svc	#0
	may	"currentel", "mrs x0, currentel"
	may	"sctlr", "mrs x3, sctlr_el1"
	may	"vbar", "msr vbar_el1, x3"
	may	"midr", "mrs x3, midr_el1"
	may	"tpidrro written", "msr tpidrro_el0, x3"
	may	"spsel", "msr spsel, #1"
	may	"eret", "eret"
	may	"hvc", "hvc #0"
	may	"tlbi", "tlbi vmalle1"
	may	"dc ivac", "dc ivac, x3"
	may	"daif written", "msr daif, x3"
	may	"daif", "mrs x3, daif"
	may	"ctr", "mrs x5, ctr_el0"
	may	"counter", "mrs x6, cntvct_el0"
	may	"frequency", "mrs x7, cntfrq_el0"
	may	"timer", "msr cntv_ctl_el0, x3"
	adr	x4, program
	may	"dc civac", "dc civac, x4"
	may	"ic ivau", "ic ivau, x4"
	sub	x5, sp, #64
	may	"dc zva", "dc zva, x5"
	may	"wfi", "wfi"
	may	"fp", "fmov d0, x3"
	may	"brk", "brk #3"
	may	"undefined", ".word 0"
	add	x4, x4, #0x2000
	may	"the kernel's page read", "ldr x3, [x4]"
	may	"written", "str x3, [x4, #8]"
	may	"the kernel's memory", "ldr x3, [x27]"
	mov	x5, #0xffff000000000000
	add	x5, x5, #0x2000
	may	"the upper half", "ldr x3, [x5, #8]"
	adr	x4, program
	may	"its code written", "str x3, [x4]"
	mov	x5, #0x4000
	add	x5, x5, x4
	may	"absent", "ldr x3, [x5]"
	adr	x28, 1f
	may	"the kernel's page executed", "b 2f"
2:	add	x5, x4, #0x2000
	br	x5
1:	adr	x28, 1f
	may	"not to execute", "b 2f"
2:	add	x5, x4, #0x3000
	br	x5
1:	adr	x28, 1f
	may	"absent, executed", "b 2f"
2:	add	x5, x4, #0x5000
	br	x5
1:	mov	w8, #3				// now what the kernel gives
	svc	#0
	may	"daif given", "mrs x3, daif"
	mov	w8, #1
	lsr	x1, x3, #6
	svc	#0
	mrs	x1, ctr_el0
	svc	#0
	mrs	x1, cntfrq_el0
	svc	#0
	fmov	d1, #2.0
	fmov	x1, d1
	svc	#0
	sub	x5, sp, #64
	mov	x1, #-1
	str	x1, [x5]
	dc	zva, x5
	dc	civac, x5
	dc	cvau, x5
	ic	ivau, x4
	ldr	x1, [x5]
	svc	#0
	mov	w8, #2
	svc	#0
	.balign	4096
ustack:	.fill	4096, 1, 0
