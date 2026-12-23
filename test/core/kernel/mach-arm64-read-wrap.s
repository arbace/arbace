# arm64 on the flat dialect (doc/core/SPEC.md §46.9; CRS23 mach-real-amd64, a review's finding of 12-23): read(0, _start, -_start), a
# length whose end wraps to 0: held off the code by name (this processor: EFAULT, 14)
# exit: 14
	.text
	.globl	_start
_start:	mov	x0, #0
	adr	x1, _start
	neg	x2, x1
	mov	x8, #63
	svc	#0
	neg	x0, x0
	mov	x8, #93
	svc	#0
