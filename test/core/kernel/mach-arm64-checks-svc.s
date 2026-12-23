# arm64 on the flat dialect (doc/core/SPEC.md §44.6, mach-speed-1223): a check passed is forgotten at a system call, merely conservatively
# (the kept ranges are the program's own statics, and what mprotect permits is crt's, checked at the store): two equal stores into a page of
# mmap's, mprotect between them, both check their kept ranges (:counts; the control
# :checks-through-calls, one)
# exit: 0
# judge: cpu
	.text
	.globl	_start
	.type	_start,@function
_start:	mov	x0, #0
	mov	x1, #0x1000
	mov	x2, #3
	mov	x3, #0x22
	mov	x4, #-1
	mov	x5, #0
	mov	x8, #222
	svc	#0
	mov	x20, x0
	str	x20, [x20]
	mov	x0, x20
	mov	x1, #0x1000
	mov	x2, #3
	mov	x8, #226
	svc	#0
	str	x20, [x20]
	mov	x0, #0
	mov	x8, #93
	svc	#0
	.size	_start, .-_start
