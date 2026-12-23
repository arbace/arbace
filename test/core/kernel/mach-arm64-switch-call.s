# arm64 on the flat dialect (doc/core/SPEC.md §47.5), the twin of mach-amd64-switch-call: a tail call to what a function has returned in x0, in a function that
# holds a switch and has made a sum in x0 before that call.
# exit: 37
# judge: cpu
	.text
	.globl	_start
	.type	_start,@function
_start:	mov	x0, #0
	bl	picked
	mov	x19, x0
	mov	x0, #1
	bl	picked
	add	x0, x0, x19
	mov	x8, #93
	svc	#0
	.size	_start, .-_start
	.globl	picked
	.type	picked,@function
picked:	adrp	x1, table
	add	x1, x1, :lo12:table
	ldr	w1, [x1, w0, uxtw #2]
	adr	x2, .La
	add	x1, x2, w1, sxtw #2
	br	x1
.La:	mov	x0, #7
	ret
.Lb:	mov	x20, x30
	add	x0, x0, x1
	bl	pick
	mov	x30, x20
	br	x0
	.size	picked, .-picked
	.globl	pick
	.type	pick,@function
pick:	adrp	x0, last
	ldr	x0, [x0, :lo12:last]
	ret
	.size	pick, .-pick
	.globl	thirty
	.type	thirty,@function
thirty:	mov	x0, #30
	ret
	.size	thirty, .-thirty
	.section .rodata
	.p2align 2
table:	.word	(.La-.La)/4, (.Lb-.La)/4
	.data
	.p2align 3
last:	.quad	thirty
