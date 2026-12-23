# arm64 on the flat dialect (§47.5, CRS23-A8-B23): a callee that defines x1 after reading CNTVCT_EL0 on one path only: the caller that reads
# x1 is refused.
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
1:	ret
