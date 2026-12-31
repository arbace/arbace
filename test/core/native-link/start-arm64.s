// Our own writing: the start of the program of native-link-check for arm64, and its one system call beside the exit.
	.text
	.globl	_start
	.type	_start, %function
_start:
	mov	x29, #0
	mov	x30, #0
	mov	x0, sp
	and	sp, x0, #-16
	bl	run
	mov	x8, #94
	svc	#0
	.size	_start, .-_start
	.globl	put
	.type	put, %function
put:
	mov	x2, x1
	mov	x1, x0
	mov	x0, #1
	mov	x8, #64
	svc	#0
	ret
	.size	put, .-put
