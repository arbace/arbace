# arm64 on the flat dialect (doc/core/SPEC.md §47.11; CRS23 mach-real-arm64): f ends in a call of r, which does come back, and so f falls
# into the next function g, as no compiler writes it (mach-arm64-noreturn's call never comes back). The lowering takes a call at a function's
# end for one that does not come back: where the processor would run into g (exit 9), flat stops by name, never runs on.
# exit: 9
	.text
	.globl	_start
	.type	_start,@function
_start:	bl	f
	mov	x0, #1
	mov	x8, #93
	svc	#0
	.globl	f
	.type	f,@function
f:	mov	x0, #5
	bl	r
	.globl	g
	.type	g,@function
g:	mov	x0, #9
	mov	x8, #93
	svc	#0
	.globl	r
	.type	r,@function
r:	ret
