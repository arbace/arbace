# arm64 on the flat dialect (§47.5; CRS23 crs23-fpsr, the program of mach-arm64-undef-live before it): FPSR read and returned (0/0 sets IOC,
# bit 0), which its caller reads: FPSR's exceptions are cells, so it lowers and exits with the processor's 1.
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
