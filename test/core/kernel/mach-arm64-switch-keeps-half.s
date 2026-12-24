# arm64 on the flat dialect (doc/core/SPEC.md §47.5; CRS23 mach-real-arm64): mach-arm64-switch-keeps with clang's -O2 table of halves (ldrh by the index, lsl #1: Lua's luaK_posfix),
# the case an add of the entry shifted by lsl #2 to an adr's base. x9 kept over a call of the function that holds the switch; a function
# called through a register leaves x9 without a value (mrs of cntvct_el0, §47.1): the switch, a jump through one, does not go there (the
# control :switch-anywhere: refused).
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
picked:	cmp	w0, #1
	b.hi	.Lout
	mov	w8, w0
	adrp	x1, table
	add	x1, x1, :lo12:table
	adr	x2, .La
	ldrh	w1, [x1, x0, lsl #1]
	add	x1, x2, x1, lsl #2
	br	x1
.La:	mov	x0, #10
	ret
.Lb:	mov	x0, #20
	ret
.Lout:	mov	x0, #0
	ret
	.size	picked, .-picked
	.globl	ask
	.type	ask,@function
ask:	mrs	x9, cntvct_el0
	ret
	.size	ask, .-ask
	.section .rodata
	.p2align 1
table:	.hword	(.La-.La)/4, (.Lb-.La)/4
	.data
	.p2align 3
asks:	.quad	ask
