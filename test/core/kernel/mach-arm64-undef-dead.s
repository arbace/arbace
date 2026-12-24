# arm64 on the flat dialect (doc/core/SPEC.md §47.5, CRS23-A8-B23): MRS of CNTVCT_EL0 whose value nothing reads lowers to nothing: f writes x1
# again on both of its paths before it returns, and the caller reads only that.
# exit: 5
# judge: cpu
	.text
	.globl	_start
_start:	mov	x0, #1
	bl	f
	mov	x0, x1
	mov	x8, #93
	svc	#0
f:	mrs	x1, cntvct_el0
	cbz	x0, 1f
	mov	x1, #5
1:	mov	x1, #5
	ret
