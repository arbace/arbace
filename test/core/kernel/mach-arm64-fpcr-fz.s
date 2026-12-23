# crs23-fpcr-1223 (doc/core/SPEC.md §47.13): MSR of FPCR with FZ (flush denormals to zero, bit 24) besides the rounding mode, which the
# lowered code has no meaning for: a trap by name. This processor sets it, and the status is FZ read back
# exit: 1
	.text
	.globl	_start
_start:	mov	x0, #0x1400000
	msr	fpcr, x0
	mrs	x0, fpcr
	lsr	x0, x0, #24
	and	x0, x0, #1
	msr	fpcr, xzr
	mov	x8, #93
	svc	#0
