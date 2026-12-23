# arm64 on the flat dialect (doc/core/SPEC.md §44.6, mach-speed-1223): a check every path has passed is not made again. The first access by SP
# checks its alignment and the first store at each place its kept ranges; the loop's accesses and the store after it are known passed, on the
# path in and on the way back alike: one alignment check and two kept checks in the text (:counts). 3 three times: 9
# exit: 9
# judge: cpu
	.text
	.globl	_start
	.type	_start,@function
_start:	sub	sp, sp, #32
	mov	x1, #3
	str	x1, [sp]
	str	x1, [sp, #8]
	mov	x2, #0
1:	ldr	x3, [sp]
	add	x2, x2, x3
	str	x2, [sp, #8]
	subs	x1, x1, #1
	b.ne	1b
	ldr	x0, [sp, #8]
	add	sp, sp, #32
	mov	x8, #93
	svc	#0
	.size	_start, .-_start
