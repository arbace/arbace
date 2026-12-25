# asm-large-1225 (doc/core/SPEC.md §46.10): the break moved 200 MiB past where it starts (past 128 MiB; Linux's RLIMIT_DATA unlimited): the new break is
# the one asked for, and its first and last bytes hold what is stored there, 9 and 9
# exit: 18
	.text
	.globl	_start
_start:	mov	x0, #0
	mov	x8, #214
	svc	#0
	mov	x19, x0
	mov	x9, #0xc800000
	add	x20, x19, x9
	mov	x0, x20
	mov	x8, #214
	svc	#0
	cmp	x0, x20
	b.ne	1f
	mov	w10, #9
	strb	w10, [x20, #-1]
	strb	w10, [x19]
	ldrb	w0, [x20, #-1]
	ldrb	w11, [x19]
	add	w0, w0, w11
	mov	x8, #93
	svc	#0
1:	mov	x0, #1
	mov	x8, #93
	svc	#0
