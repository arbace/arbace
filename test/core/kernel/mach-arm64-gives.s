# arm64 on the flat dialect (doc/core/SPEC.md §44.6, mach-speed-1223): a cell the state already holds is not given again before a call. The
# second call gives x1, set since the first; the third gives nothing, x0 taken back after the second and x1 given before it: its text has at
# most :lines' lines. 0 + 1, + 2, + 2: 5
# exit: 5
# judge: cpu
	.text
	.globl	_start
	.type	_start,@function
_start:	mov	x0, #0
	mov	x1, #1
	bl	f
	mov	x1, #2
	bl	f
	bl	f
	mov	x8, #93
	svc	#0
	.size	_start, .-_start

	.type	f,@function
f:	add	x0, x0, x1
	ret
	.size	f, .-f
