# arm64 on the flat dialect (doc/core/SPEC.md §44.6, mach-speed-2-1223): a cell the state already holds is not given again before a call.
# The second call gives x1, set since the first, and not x0, taken back after the first; the third gives neither, and exit only x8: its
# text has at most :lines' lines (x30, which each BL sets, is given each time). 0 + 1, + 2, + 2: 5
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
