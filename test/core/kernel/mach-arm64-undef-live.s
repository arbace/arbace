# arm64 on the flat dialect (§47.5, CRS23-A8-B23): the virtual counter (CNTVCT_EL0, which no two runs share; FPSR before crs23-fpsr) read
# and returned, which its caller reads: refused there, a read of a cell that may have no defined value; the summary of f, the cells it may
# return undefined, is what finds it.
# exit: 0
# judge: cpu
	.text
	.globl	_start
_start:	bl	f
	lsr	x0, x0, #63
	mov	x8, #93
	svc	#0
f:	mrs	x0, cntvct_el0
	ret
