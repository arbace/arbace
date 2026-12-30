# A program under a debugger (doc/asm/KERNEL-EMU-SURVEY.md §8): software step, breakpoints and watchpoints at EL0, by the exception each gives, where it goes
# on, and what the state saved says of the step. A line: the vector, ESR, SPSR, (FAR), the return address, FAR for a watchpoint.
# with: lib/virt.s lib/mmu.s
# section-start: .text=0x40200000
# stdout: "a step 0000000000000008 00000000cb000022 0000000000000000 0000008000000004\n"
# stdout: "none to step 0000000000000008 00000000ca000022 0000000000000000 0000008000000000\n"
# stdout: "a call 0000000000000008 0000000056000002 0000000000000000 0000008000000014\n"
# stdout: "an undefined instruction 0000000000000008 0000000002000000 0000000000200000 0000008000000014\n"
# stdout: "a load alone 0000000000000008 00000000cb000062 0000000000000000 000000800000001c\n"
# stdout: "a load of nothing 0000000000000008 0000000092000007 0000000000200000 000000800000001c\n"
# stdout: "a jump 0000000000000008 00000000cb000022 0000000000000000 0000008000000008\n"
# stdout: "a brk 0000000000000008 00000000f2000005 0000000000200000 0000008000000024\n"
# stdout: "not switched on 0000000000000008 0000000056000001 0000000000000000 0000008000000010\n"
# stdout: "bits the processor has not 0000000000000008 0000000056000001 0000000000000000 0000008000000010\n"
# stdout: "a breakpoint, not switched on 0000000000000008 0000000056000001 0000000000000000 0000008000000010\n"
# stdout: "a breakpoint 0000000000000008 00000000c2000022 0000000000000000 0000008000000008\n"
# stdout: "a step to it 0000000000000008 00000000cb000022 0000000000000000 0000008000000008\n"
# stdout: "a step at it 0000000000000008 00000000c2000022 0000000000200000 0000008000000008\n"
# stdout: "the kernel's alone 0000000000000008 0000000056000001 0000000000000000 0000008000000010\n"
# stdout: "a load 0000000000000008 00000000d2000022 0000000000000000 0000008000000028 0000008000001010\n"
# stdout: "a store 0000000000000008 00000000d2000062 0000000000000000 0000008000000030 0000008000001010\n"
# stdout: "a pair 0000000000000008 00000000d2000062 0000000000000000 0000008000000038 0000008000001010\n"
# stdout: "beside it 0000000000000008 0000000056000006 0000000000000000 000000800000004c\n"
# stdout: "a load to step 0000000000000008 00000000d2000022 0000000000200000 0000008000000028 0000008000001010\n"
# stdout: "a load, stores watched 0000000000000008 0000000056000003 0000000000000000 0000008000000030\n"
# stdout: "a store, stores watched 0000000000000008 00000000d2000062 0000000000000000 0000008000000030 0000008000001010\n"
# stdout: "the byte before 0000000000000008 0000000056000007 0000000000000000 0000008000000054\n"
# stdout: "the byte 0000000000000008 00000000d2000062 0000000000000000 0000008000000054 0000008000001014\n"
# stdout: "a store before it 0000000000000008 0000000056000004 0000000000000000 0000008000000038\n"
# stdout: "in the range 0000000000000008 00000000d2000022 0000000000000000 000000800000005c 000000800000107c\n"
# stdout: "behind the range 0000000000000008 000000005600000a 0000000000000000 000000800000006c\n"
# stdout: "many 0000000000000100\n"
# stdout: "end\n"
	.globl	_start
	.text
	.macro	go name, label, spsr		// the program from label on, until its exception
	adr	x0, 7f
	bl	say
	b	8f
7:	.asciz	"\name"
	.balign	4
8:	adr	x0, \label
	ldr	x1, =\spsr
	bl	run
	.endm
	.macro	debug mdscr
	ldr	x9, =\mdscr
	msr	mdscr_el1, x9
	isb
	.endm
	SS = 0x200000
_start:	bl	v_init
	bl	mmu_on
	adr	x1, program
	ldr	x2, =0x00200000000007c7		// a program's page, not the kernel's to execute
	orr	x1, x1, x2
	mov	x0, #0
	bl	put
	adr	x1, data
	ldr	x2, =0x0060000000000747		// its data, to read and write
	orr	x1, x1, x2
	mov	x0, #1
	bl	put
	adr	x1, back
	adr	x9, hook
	str	x1, [x9]
	msr	oslar_el1, xzr
	mov	x19, #0x8000000000
	add	x19, x19, #0x1000		// the program's data
	debug	0x1001
	go	"a step", one, SS
	go	"none to step", one, 0
	go	"a call", call, SS
	go	"an undefined instruction", undef, SS
	go	"a load alone", alone, SS
	go	"a load of nothing", absent, SS
	go	"a jump", jump, SS
	go	"a brk", stop, SS
	debug	0x1000
	go	"not switched on", one, SS
	go	"bits the processor has not", one, 0x1001000	// DIT and SSBS
	mov	x9, #0x8000000000
	add	x9, x9, #8
	msr	dbgbvr1_el1, x9
	mov	x9, #0x1e5			// for EL0
	msr	dbgbcr1_el1, x9
	go	"a breakpoint, not switched on", one, 0
	debug	0x9000
	go	"a breakpoint", one, 0
	debug	0x9001
	go	"a step to it", second, SS
	go	"a step at it", third, SS
	debug	0x9000
	mov	x9, #0x1e3			// for EL1
	msr	dbgbcr1_el1, x9
	isb
	go	"the kernel's alone", one, 0
	msr	dbgbcr1_el1, xzr
	add	x9, x19, #0x10
	msr	dbgwvr0_el1, x9
	ldr	x9, =0x1ffd			// eight bytes, loads and stores, EL0
	msr	dbgwcr0_el1, x9
	isb
	go	"a load", load, 0
	go	"a store", store, 0
	go	"a pair", pair, 0
	go	"beside it", beside, 0
	debug	0x9001
	go	"a load to step", load, SS
	debug	0x9000
	ldr	x9, =0x1ff5			// stores alone
	msr	dbgwcr0_el1, x9
	isb
	go	"a load, stores watched", load, 0
	go	"a store, stores watched", store, 0
	mov	x9, #0x615			// bytes 4 and 5
	msr	dbgwcr0_el1, x9
	isb
	go	"the byte before", byte3, 0
	go	"the byte", byte4, 0
	add	x9, x19, #0x18
	msr	dbgwvr0_el1, x9
	mov	x9, #0x1e15			// the next eight's upper half
	msr	dbgwcr0_el1, x9
	isb
	go	"a store before it", store, 0
	add	x9, x19, #0x40
	msr	dbgwvr0_el1, x9
	ldr	x9, =0x06001ffd			// 64 bytes
	msr	dbgwcr0_el1, x9
	isb
	go	"in the range", range, 0
	go	"behind the range", behind, 0
	adr	x9, data
	ldr	x10, [x9, #0x48]		// the kernel's own access
	msr	dbgwcr0_el1, xzr
	debug	0x1001
	adr	x0, m_many			// steps, and the time they take
	bl	say
	mrs	x22, cntvct_el0
	mov	x24, #1600
	mov	x23, #0x8000000000
	mov	x1, #SS
1:	adr	x9, 2f
	adr	x10, resume
	str	x9, [x10]
	msr	elr_el1, x23
	msr	spsr_el1, x1
	eret
	.balign	4
2:	subs	x24, x24, #1
	b.ne	1b
	mrs	x23, cntvct_el0
	sub	x0, x23, x22
	lsr	x0, x0, #4
	bl	hex
	bl	nl
	b	finish

run:	mov	x28, x30
	adr	x2, program
	sub	x0, x0, x2
	mov	x2, #0x8000000000
	add	x0, x0, x2
	msr	elr_el1, x0
	msr	spsr_el1, x1
	adr	x1, 1f
	adr	x9, resume
	str	x1, [x9]
	eret
1:	adr	x9, seen
	ldp	x20, x21, [x9, #24]
	ldr	x26, [x9, #8]
	adr	x9, seen
	ldr	x0, [x9]
	bl	hex
	mov	x0, x26
	bl	hex
	adr	x9, seen
	ldr	x0, [x9, #16]
	bl	hex
	mov	x0, x21
	bl	hex
	lsr	x26, x26, #26
	cmp	x26, #0x34
	b.ne	2f
	mov	x0, x20
	bl	hex
2:	bl	nl
	mov	x30, x28
	ret
back:	mov	x9, #0x3c5
	msr	spsr_el1, x9
	ret
	.ltorg
m_many:	.asciz	"many"
	.balign	4096
program:
one:	nop
second:	nop
third:	nop
	svc	#1
call:	svc	#2
undef:	.inst	0
alone:	ldxr	x3, [x19]
absent:	ldr	x3, [x19, #0x1000]
jump:	b	third
stop:	brk	#5
load:	ldr	x3, [x19, #0x10]
	svc	#3
store:	str	x3, [x19, #0x10]
	svc	#4
pair:	stp	x3, x4, [x19, #8]
	svc	#5
beside:	ldr	x3, [x19, #8]
	str	x3, [x19, #0x18]
	svc	#6
byte3:	strb	w3, [x19, #0x13]
	svc	#7
byte4:	strb	w3, [x19, #0x14]
	svc	#8
range:	ldr	w3, [x19, #0x7c]
	svc	#9
behind:	ldr	w3, [x19, #0x80]
	svc	#10
	.balign	4096
data:	.fill	512, 8, 0
