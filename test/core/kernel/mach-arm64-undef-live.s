# arm64 on the flat dialect (§47.5, CRS23-A8-B23): FPSR read and returned (0/0 sets IOC, bit 0), which its caller reads: refused there, a
# read of a cell that may have no defined value; the summary of f, the cells it may return undefined, is what finds it.
# exit: 1
# judge: cpu
	.text
	.globl	_start
_start:	bl	f
	and	x0, x0, #1
	mov	x8, #93
	svc	#0
f:	movi	v1.2s, #0
	fdiv	s0, s1, s1
	mrs	x0, fpsr
	ret
