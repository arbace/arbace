# arm64 on the flat dialect (doc/core/SPEC.md §47.11; CRS23 mach-real-arm64, from a073's reading, its rd-pad): mach-arm64-noreturn with
# alignment padding (nops, .p2align 6) between the noreturn call at f's end and g: the call is at f's end still (flat.ae's padding?), never
# a fall through the nops into g, which stores x9 (the control :padding-unskipped: refused). The processor: 7.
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
	.p2align 6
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
