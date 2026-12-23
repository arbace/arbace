# crs23-fpsr's second cut (doc/core/SPEC.md §47.12; a51b's probe): g reaches f by a tail branch, and _start reads what f read of FPSR,
# followed through used-back's tail branch: kept (0/0 sets IOC, bit 0). The control :returns-unfollowed refuses _start's read of x0.
# exit: 1
	.text
	.globl	_start
_start:	bl	g
	and	x0, x0, #1
	mov	x8, #93
	svc	#0
	brk	#0
g:	movi	v1.2s, #0
	b	f
f:	fdiv	s0, s1, s1
	mrs	x0, fpsr
	ret
