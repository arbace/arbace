# Two builds of one program, of our own writing, that differ in the instructions by which a kernel rules the processor: the TLB's and the caches', the barriers, the
# registers, the interrupt mask, waiting, the firmware's calls, eret; or in where among them the memory is written (doc/asm/KERNEL-EMU-SURVEY.md §8, "The instructions that rule the
# processor"). A line that begins with #LETTERS| is in the builds these letters name, #!LETTERS| in all but those (bin/repr-asm a64m-check). Builds a and b are the same: other registers, a frame of another size, two
# stores in another order between the same two barriers, one store twice, another length of the code that is written to the memory. The others:
#   flush  c the tlbi left out, d of another page, e of another kind, f for this processor alone, g before the store and its dsb, h the dsb before it left out, i stronger, j of another
#          domain, k the isb left out, l the store behind the dsb, m of another address space, n one page less of three
#   mail   o the dmb left out, p of another kind, q the two stores changed over
#   mask   r the daifset left out, s of more bits, t the store before it, u the daifclr left out: it returns with interrupts masked, v by msr daif of another value,
#          w the second store, which gives the lock back, behind the daifclr
#   rule   x tpidr_el0 of another value, y left out, z sctlr_el1 of another value, A ttbr0_el1 left out, B the isb between the two left out, C msr spsel, #1 left out
#   clean  E the dc of another line, F the ic left out, G another dc, H one line less of three, I ic iallu for ialluis
#   wait   J the sev left out, K the wfi left out, L wfe for yield, M a sevl more
#   call   N another argument, O the hvc left out, P another function of the firmware's
#   back   Q the eret left out, a branch for it, R to a state with interrupts masked
#   order  D the stlr a str, U the ldar a ldr, V the ldaxr a ldxr, W the stlxr a stxr, X the store before the stlr behind it
#   atom   Y, against it: Z casal without its order, 1 ldaddal without its release, 2 swpl without its release, 3 the ldar a ldapr; for a processor that has these
#   drop   8 the store behind the tlbi before it
#   near   4 the store behind 8 events more, which is as far as it's told, 5 behind 9, which is only counted
#   again  6 the first of two stores to one place behind the dsb between them, to the second; b has its small variable at another place of its word, and the pointer's value is another address
#   thrice 7 the second of three stores to one place behind the dsb: both write the place on both sides of it, so it's only counted
#   stray  9 the tlbi of another page, both of a stack that isn't the kernel's, as a program's
#   back   0 to one instruction further on
#   idle   no build enters it: the list of what no comparison covers has to name it
#   keys   S, T a key for signed pointers of another value: the machine has no such register, and stops
# with: lib/virt.s
# section-start: .text=0x40200000
	.globl	_start, _stext, _etext
	.text
_stext:
	.type	_start, @function
_start:	bl	v_init
	adr	x0, table
	mov	x1, #0x5000
	bl	flush
	bl	mail
	bl	mask
	msr	daifset, #15
	bl	rule
	bl	clean
	mov	x9, #0x08000000			// the virtual timer's interrupt waits, masked, for the wfi
	add	x10, x9, #0x10000
	mov	w11, #1
	str	w11, [x9]
	str	w11, [x10]
	mov	w11, #0xf0
	str	w11, [x10, #4]
	mov	w11, #0x08000000
	str	w11, [x9, #0x100]
	msr	cntv_cval_el0, xzr
	mov	x11, #1
	msr	cntv_ctl_el0, x11
	bl	wait
	msr	cntv_ctl_el0, xzr
	bl	call
	bl	back
	mov	x9, sp				// a stack that isn't the kernel's
	mov	x10, #0x7f8000
	mov	sp, x10
	nop
	mov	sp, x9
	bl	stray
	bl	order
	bl	drop
	bl	near
	bl	again
	bl	thrice
#YZ123|	bl	atom
#ST|	bl	keys
	bl	last
	mov	x0, #0x0008			// SYSTEM_OFF
	movk	x0, #0x8400, lsl #16
	hvc	#0
	b	.
	.size	_start, .-_start

	.type	flush, @function
flush:
#g|	lsr	x9, x1, #12
#g|	tlbi	vae1is, x9
#b|	sub	sp, sp, #32
#b|	str	x30, [sp, #8]
#!l|	str	xzr, [x0]
#!hi|	dsb	ishst
#i|	dsb	ish
#l|	str	xzr, [x0]
#!bdg|	lsr	x9, x1, #12
#b|	lsr	x12, x1, #12
#d|	lsr	x9, x1, #13
#m|	orr	x9, x9, #1 << 48
#!bcefg|	tlbi	vae1is, x9
#b|	tlbi	vae1is, x12
#e|	tlbi	vale1is, x9
#f|	tlbi	vae1, x9
#!j|	dsb	ish
#j|	dsb	nsh
#!k|	isb
	mov	x9, #0x7000
	tlbi	vaae1is, x9
	add	x9, x9, #1
	tlbi	vaae1is, x9
	add	x9, x9, #1
#!n|	tlbi	vaae1is, x9
	dsb	ish
#b|	ldr	x30, [sp, #8]
#b|	add	sp, sp, #32
	ret
	.size	flush, .-flush

	.type	mail, @function
mail:	adr	x10, letter
	mov	w9, #7
	mov	w11, #1
#!bq|	str	w9, [x10]
#!bq|	str	w9, [x10, #4]
#b|	str	w9, [x10, #4]
#b|	str	w11, [x10]
#b|	str	w9, [x10]
#q|	str	w11, [x10, #8]
#!op|	dmb	ishst
#p|	dmb	ishld
#!q|	str	w11, [x10, #8]
#q|	str	w9, [x10]
#q|	str	w9, [x10, #4]
	dmb	ish
	ret
	.size	mail, .-mail

	.type	mask, @function
mask:	adr	x10, lock
	mov	w9, #1
	msr	daifclr, #15
#t|	str	w9, [x10]
#!rs|	msr	daifset, #2
#s|	msr	daifset, #3
#!t|	str	w9, [x10]
	str	w9, [x10, #8]
#!w|	str	wzr, [x10]
#!uv|	msr	daifclr, #2
#v|	mov	x9, #0x40
#v|	msr	daif, x9
#w|	str	wzr, [x10]
	ret
	.size	mask, .-mask

	.type	rule, @function
rule:
#!x|	mov	x9, #0x3000
#x|	mov	x9, #0x4000
#!y|	msr	tpidr_el0, x9
	mrs	x9, sctlr_el1
#z|	orr	x9, x9, #0x200			// a program may write its interrupt mask
	msr	sctlr_el1, x9
#!B|	isb
	mov	x9, #0x40000000
#!A|	msr	ttbr0_el1, x9
	isb
#!C|	msr	spsel, #1
	ret
	.size	rule, .-rule

	.type	clean, @function
clean:	adr	x9, lines
#!E|	add	x10, x9, #64
#E|	add	x10, x9, #128
#!G|	dc	cvau, x10
#G|	dc	civac, x10
	dsb	ish
#!F|	ic	ivau, x10
	dsb	ish
	isb
	dc	cvac, x9
	add	x9, x9, #64
	dc	cvac, x9
	add	x9, x9, #64
#!H|	dc	cvac, x9
	dsb	sy
#!I|	ic	ialluis
#I|	ic	iallu
	dsb	ish
	isb
	ret
	.size	clean, .-clean

	.type	wait, @function
wait:
#!J|	sev
#M|	sevl
#!L|	yield
#L|	wfe
#!K|	wfi
	ret
	.size	wait, .-wait

	.type	call, @function
call:	mov	x0, #0x0004			// AFFINITY_INFO
	movk	x0, #0xc400, lsl #16
#P|	mov	x0, #0x84000000			// PSCI_VERSION
#!N|	mov	x1, #0
#N|	mov	x1, #1
	mov	x2, #0
#b|	mov	x5, #77				// no argument of this one
#!O|	hvc	#0
	mov	x0, #0
	ret
	.size	call, .-call

	.type	back, @function
back:
#!0|	adr	x9, 1f
#0|	adr	x9, 2f
	msr	elr_el1, x9
#!R|	mov	x9, #0x345
#R|	mov	x9, #0x3c5
	msr	spsr_el1, x9
#!Q|	eret
#Q|	adr	x9, 1f
#Q|	br	x9
1:	nop
2:	ret
	.size	back, .-back

	.type	order, @function
order:	adr	x10, gate
	mov	w9, #1
#!X|	str	w9, [x10, #8]
#!D|	stlr	w9, [x10]
#D|	str	w9, [x10]
#X|	str	w9, [x10, #8]
#!U|	ldar	w11, [x10]
#U|	ldr	w11, [x10]
#!V|	ldaxr	w11, [x10]
#V|	ldxr	w11, [x10]
	add	w11, w11, #1
#!W|	stlxr	w12, w11, [x10]
#W|	stxr	w12, w11, [x10]
	sub	sp, sp, #32
#b|	sub	sp, sp, #32
#!b|	stlr	xzr, [sp]			// of a frame: the instruction alone counts
#b|	add	x9, sp, #16
#b|	stlr	xzr, [x9]
#b|	add	sp, sp, #32
	add	sp, sp, #32
	ret
	.size	order, .-order

#YZ123|	.type	atom, @function
#YZ123|atom:	adr	x10, gate
#YZ123|	mov	w9, #2
#Y123|	casal	w9, w11, [x10]
#Z|	cas	w9, w11, [x10]
#YZ23|	ldaddal	w9, w11, [x10]
#1|	ldadda	w9, w11, [x10]
#YZ13|	swpl	w9, w11, [x10]
#2|	swp	w9, w11, [x10]
#YZ12|	ldar	w11, [x10]
#3|	ldapr	w11, [x10]
#YZ123|	ret
#YZ123|	.size	atom, .-atom

	.type	stray, @function
stray:
#!9|	mov	x9, #0x7f4
#9|	mov	x9, #0x7f6
	tlbi	vae1is, x9
	dsb	ish
	ret
	.size	stray, .-stray

	.type	drop, @function
drop:	adr	x10, marks
	mov	w9, #5
#8|	str	w9, [x10]
	tlbi	vmalle1
#!8|	str	w9, [x10]
	dsb	nsh
	isb
	ret
	.size	drop, .-drop

	.type	near, @function
near:	adr	x10, marks
	mov	w9, #6
#!45|	str	w9, [x10, #8]
	sev
	sev
	sev
	sev
	sev
	sev
	sev
	sev
#4|	str	w9, [x10, #8]
	sev
#5|	str	w9, [x10, #8]
	dsb	sy
	ret
	.size	near, .-near

	.type	again, @function
again:	adr	x10, small
	adr	x11, leads
	adr	x12, table
	mov	w9, #0x101
	str	x12, [x11]
	str	w9, [x10]
	adr	x10, marks
	mov	w9, #7
#!6|	str	w9, [x10, #16]
	dsb	ish
#6|	str	w9, [x10, #16]
	add	w9, w9, #1
	str	w9, [x10, #16]
	dsb	ish
	ret
	.size	again, .-again

	.type	thrice, @function
thrice:	adr	x10, marks
	mov	w9, #3
	str	w9, [x10, #24]
	mov	w9, #1
#!7|	str	w9, [x10, #24]
	dsb	ish
#7|	str	w9, [x10, #24]
	mov	w9, #2
	str	w9, [x10, #24]
	dsb	ish
	ret
	.size	thrice, .-thrice

	.type	idle, @function
idle:	dsb	sy
	wfi
	ret
	.size	idle, .-idle

	.type	keys, @function
keys:
#S|	mov	x9, #1
#T|	mov	x9, #2
	msr	s3_0_c2_c1_0, x9		// apiakeylo_el1
	ret
	.size	keys, .-keys

	.type	last, @function
last:	ret
	.size	last, .-last
_etext:

	.data
	.p2align 6
	.type	lines, @object
lines:	.space	256
	.size	lines, 256
	.type	table, @object
table:	.quad	3
	.size	table, 8
	.type	letter, @object
letter:	.quad	0, 0
	.size	letter, 16
	.type	marks, @object
marks:	.quad	0, 0, 0, 0
	.size	marks, 32
	.type	leads, @object
leads:	.quad	0
	.size	leads, 8
#b|	.type	other, @object
#b|other:	.long	9
#b|	.size	other, 4
	.type	small, @object
small:	.long	0
	.size	small, 4
	.p2align 3
	.type	gate, @object
gate:	.quad	0, 0
	.size	gate, 16
	.type	lock, @object
lock:	.quad	0, 0
	.size	lock, 16
