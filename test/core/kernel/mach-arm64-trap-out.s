# arm64 on the flat dialect (doc/core/SPEC.md §44.7, main's rule 5, mach-speed-1223): what a program writes before it traps is held to the
# processor's, which traps there too (SIGBUS, 135): "hi" and a newline, then a load by an SP that is no multiple of 16
# exit: 135
# stdout: "hi\n"
	.text
	.globl	_start
	.type	_start,@function
_start:	mov	x0, #1
	adr	x1, msg
	mov	x2, #3
	mov	x8, #64
	svc	#0
	sub	sp, sp, #16
	add	x9, sp, #8
	mov	sp, x9
	ldr	x3, [sp]
	mov	x0, #0
	mov	x8, #93
	svc	#0
	.size	_start, .-_start

	.data
msg:	.ascii	"hi\n"
