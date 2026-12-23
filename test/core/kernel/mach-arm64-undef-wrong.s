# arm64 on the flat dialect (undef-any-1223, doc/core/SPEC.md §47.5): mach-arm64-undef-init's call made to the wrong one, two (of two
# arguments, which reads x1, CNTVCT_EL0's top bit) through the call with x1 undefined: it traps by its name, never a run that reads 0 for x1.
# exit: 2
# judge: cpu
	.text
	.globl	_start
_start:	mrs	x1, cntvct_el0
	bl	pick0
	bl	pickt
	mov	x9, x0
	mov	x0, #2
	blr	x9
	adr	x3, word
	ldr	x0, [x3]
	mov	x1, #0
	mov	x8, #93
	svc	#0
pick0:	adr	x0, init0
	ret
pickt:	adr	x0, two
	ret
init0:	adr	x3, word
	mov	x4, #3
	str	x4, [x3]
	ret
two:	lsr	x1, x1, #63
	add	x0, x0, x1
	adr	x3, word
	str	x0, [x3]
	ret
	.data
	.p2align 3
word:	.quad	0
