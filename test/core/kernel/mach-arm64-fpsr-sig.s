# crs23-fpsr's second cut (doc/core/SPEC.md §47.12; a51b's probe): f reads FPSR into x7, which no instruction of _start reads; a handler,
# run at kill's end, keeps x7 in memory, so the read is used through the handler's state and kept. The control :returns-unfollowed
# refuses the handler's read of x7.
# exit: 1
	.text
	.globl	_start
_start:	adrp	x1, act
	add	x1, x1, :lo12:act
	adr	x9, handler
	str	x9, [x1]
	mov	x9, #0x4000000
	str	x9, [x1, #8]
	adr	x9, restorer
	str	x9, [x1, #16]
	str	xzr, [x1, #24]
	mov	x0, #10
	mov	x2, #0
	mov	x3, #8
	mov	x8, #134
	svc	#0
	bl	f
	mov	x8, #172
	svc	#0
	mov	x1, #10
	mov	x8, #129
	svc	#0
	adrp	x10, got
	add	x10, x10, :lo12:got
	ldr	x9, [x10]
	and	x0, x9, #1
	mov	x8, #93
	svc	#0
	brk	#0
f:	movi	v1.2s, #0
	fdiv	s0, s1, s1
	mrs	x7, fpsr
	ret
handler:
	adrp	x10, got
	add	x10, x10, :lo12:got
	str	x7, [x10]
	ret
restorer:
	mov	x8, #139
	svc	#0
	.data
	.p2align 3
act:	.zero	32
got:	.zero	8
