# arm64 on the flat dialect (§47.5, CRS23-A8-B23): f and g call each other; g leaves CNTVCT_EL0 in x1, which f returns as it came and _start
# reads. f is summed before g (g is entered first and finished last), so the first round says f returns x1 defined: only the fixpoint
# (f asked again when g has changed) finds the read.
# exit: 1
# judge: cpu
	.text
	.globl	_start
_start:	movi	v1.2s, #0
	fdiv	s0, s1, s1
	mov	x1, #6
	mov	x0, #2
	bl	f
	and	x0, x1, #1
	mov	x8, #93
	svc	#0
f:	stp	x29, x30, [sp, #-16]!
	bl	g
	ldp	x29, x30, [sp], #16
	ret
g:	stp	x29, x30, [sp, #-16]!
	mrs	x1, cntvct_el0
	cbz	x0, 1f
	sub	x0, x0, #1
	bl	f
1:	ldp	x29, x30, [sp], #16
	ret
