# arm64 on the flat dialect (undef-any-1223, doc/core/SPEC.md §47.5): musl's libc_start_init's shape, calls through a register to
# functions of no argument while x1 has no defined value (CNTVCT_EL0 read into it), beside an address-taken function of two (two, which
# reads x1). The call is settled per target: init0 and init1 go on, two would trap by its name; nothing is refused.
# exit: 7
# judge: cpu
	.text
	.globl	_start
_start:	mrs	x1, cntvct_el0
	bl	pickt
	bl	pick0
	mov	x9, x0
	blr	x9
	bl	pick1
	mov	x9, x0
	blr	x9
	adr	x3, word
	ldr	x0, [x3]
	mov	x1, #0
	mov	x8, #93
	svc	#0
pick0:	adr	x0, init0
	ret
pick1:	adr	x0, init1
	ret
pickt:	adr	x0, two
	ret
init0:	adr	x3, word
	mov	x4, #3
	str	x4, [x3]
	ret
init1:	adr	x3, word
	ldr	x4, [x3]
	add	x4, x4, #4
	str	x4, [x3]
	ret
two:	add	x0, x0, x1
	adr	x3, word
	str	x0, [x3]
	ret
	.data
	.p2align 3
word:	.quad	0
