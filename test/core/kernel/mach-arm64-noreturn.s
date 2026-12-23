# arm64 on the flat dialect (doc/core/SPEC.md §47.11; CRS23 mach-real-arm64, Lua's lua_error and luaG_errormsg): f's last instruction is a
# call of a function that does not come back, and the function after it, g, stores x9, which holds no defined value at the call of f (CNTVCT_EL0's,
# as mach-arm64-undef-next). A compiler writes it so for a noreturn call; the lowering takes it as a call that does not come back (a trap by
# name if it did), never a fall into g, which would have f read x9 (the control :falls-after-call: refused). leave has a way back that is never
# taken, as a function that ends in longjmp would. The processor: 7.
# exit: 7
# judge: cpu
	.text
	.globl	_start
	.type	_start,@function
_start:	mrs	x9, cntvct_el0
	bl	f
	mov	x0, #1
	mov	x8, #93
	svc	#0
	.globl	f
	.type	f,@function
f:	stp	x29, x30, [sp, #-16]!
	mov	x0, #7
	bl	leave
	.globl	g
	.type	g,@function
g:	str	x9, [sp, #-16]!
	add	sp, sp, #16
	ret
	.globl	leave
	.type	leave,@function
leave:	mov	x8, #93
	cbz	x8, 1f
	svc	#0
1:	ret
