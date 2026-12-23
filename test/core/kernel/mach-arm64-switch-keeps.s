# arm64 on the flat dialect (doc/core/SPEC.md §47.5), the twin of mach-amd64-switch-r11: x9 kept over a call of a function that holds a switch and leaves it
# alone. A function called through a register leaves x9 without a value (mrs of cntvct_el0, §47.1): the switch, a jump through one, does not go there.
# exit: 25
# judge: cpu
	.text
	.globl	_start
	.type	_start,@function
_start:	adrp	x1, asks
	ldr	x1, [x1, :lo12:asks]
	blr	x1
	mov	x9, #5
	mov	x0, #1
	bl	picked
	add	x0, x0, x9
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
.La:	mov	x0, #10
	ret
.Lb:	mov	x0, #20
	ret
	.size	picked, .-picked
	.globl	ask
	.type	ask,@function
ask:	mrs	x9, cntvct_el0
	ret
	.size	ask, .-ask
	.section .rodata
	.p2align 2
table:	.word	(.La-.La)/4, (.Lb-.La)/4
	.data
	.p2align 3
asks:	.quad	ask
