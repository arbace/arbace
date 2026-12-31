# Every instruction by its kind, of our own writing: which ones a64m compare tells of (doc/asm/KERNEL-EMU-SURVEY.md §8, "Which instruction is of which kind"). Nothing here is ever
# entered: `a64m compare --ruling FILE` finds the instructions in the code, and bin/repr-asm a64m-check holds their names to the document's lines.
# with: lib/virt.s
# section-start: .text=0x40200000
	.globl	_start, _stext, _etext
	.text
_stext:
	.type	_start, @function
_start:	mov	x0, #0x0008			// SYSTEM_OFF
	movk	x0, #0x8400, lsl #16
	hvc	#0
	b	.
	.size	_start, .-_start

	.type	rules, @function
rules:	isb
	sb
	yield
	wfe
	wfi
	sev
	sevl
	esb
	csdb
	msr	daifset, #2
	msr	daifclr, #2
	msr	spsel, #1
	msr	pan, #1
	msr	dit, #1
	msr	ssbs, #1
	msr	tpidr_el0, x0
	msr	sctlr_el1, x0
	msr	vbar_el1, x0
	tlbi	vmalle1
	tlbi	vae1is, x0
	dc	civac, x0
	dc	isw, x0
	ic	iallu
	ic	ivau, x0
	at	s1e1r, x0
	hvc	#0
	smc	#0
	eret
	.size	rules, .-rules

	.type	orders, @function
orders:	dsb	ish
	dmb	ish
	ldar	x0, [x1]
	ldarb	w0, [x1]
	ldapr	x0, [x1]
	ldapur	x0, [x1, #8]
	stlr	x0, [x1]
	stlrh	w0, [x1]
	stlur	x0, [x1, #8]
	ldaxr	x0, [x1]
	ldaxp	x0, x2, [x1]
	stlxr	w2, x0, [x1]
	stlxp	w2, x0, x3, [x1]
	casa	x0, x2, [x1]
	casl	x0, x2, [x1]
	casal	x0, x2, [x1]
	caspa	x0, x1, x2, x3, [x4]
	caspl	x0, x1, x2, x3, [x4]
	caspal	x0, x1, x2, x3, [x4]
	swpa	x0, x2, [x1]
	swpl	x0, x2, [x1]
	swpal	x0, x2, [x1]
	ldadda	x0, x2, [x1]
	ldaddl	x0, x2, [x1]
	ldaddal	x0, x2, [x1]
	ldclra	x0, x2, [x1]
	ldclrl	x0, x2, [x1]
	ldclral	x0, x2, [x1]
	ldeora	x0, x2, [x1]
	ldeorl	x0, x2, [x1]
	ldeoral	x0, x2, [x1]
	ldseta	x0, x2, [x1]
	ldsetl	x0, x2, [x1]
	ldsetal	x0, x2, [x1]
	ldsmaxa	x0, x2, [x1]
	ldsmaxl	x0, x2, [x1]
	ldsmaxal	x0, x2, [x1]
	ldsmina	x0, x2, [x1]
	ldsminl	x0, x2, [x1]
	ldsminal	x0, x2, [x1]
	ldumaxa	x0, x2, [x1]
	ldumaxl	x0, x2, [x1]
	ldumaxal	x0, x2, [x1]
	ldumina	x0, x2, [x1]
	lduminl	x0, x2, [x1]
	lduminal	x0, x2, [x1]
	ret
	.size	orders, .-orders

	.type	untold, @function
untold:	nop
	paciasp
	autiasp
	xpaclri
	bti	c
	clrex
	msr	nzcv, x0
	dc	zva, x0
	ldr	x0, [x1]
	str	x0, [x1]
	ldxr	x0, [x1]
	stxr	w2, x0, [x1]
	cas	x0, x2, [x1]
	casp	x0, x1, x2, x3, [x4]
	swp	x0, x2, [x1]
	ldadd	x0, x2, [x1]
	prfm	pldl1keep, [x1]
	mrs	x0, sctlr_el1
	svc	#0
	brk	#0
	ret
	.size	untold, .-untold
_etext:
