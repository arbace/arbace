# mach-signals-1223 (doc/core/SPEC.md §44.10): SIGUSR2, whose action is the default, is blocked by SIGUSR1's sa_mask, both pending and unblocked
# together: on Linux SIGUSR1's handler runs, and writes its line, before SIGUSR2 ends the program
# exit: 140
# stdout: "handler\n"
	.text
	.globl	_start
_start:
	mov	x22, #1
	mov	x8, #172
	svc	#0
	adrp	x9, mypid
	str	x0, [x9, :lo12:mypid]
	mov	x22, #2
	mov	x0, #10
	adrp	x1, first
	add	x1, x1, :lo12:first
	mov	x2, #0
	mov	x3, #8
	mov	x8, #134
	svc	#0
	cmp	x0, #0
	b.ne	fail
	mov	x22, #3
	mov	x0, #0
	adrp	x1, set
	add	x1, x1, :lo12:set
	mov	x2, #0
	mov	x3, #8
	mov	x8, #135
	svc	#0
	cmp	x0, #0
	b.ne	fail
	mov	x22, #4
	adrp	x0, mypid
	ldr	x0, [x0, :lo12:mypid]
	mov	x1, #10
	mov	x8, #129
	svc	#0
	cmp	x0, #0
	b.ne	fail
	mov	x22, #5
	adrp	x0, mypid
	ldr	x0, [x0, :lo12:mypid]
	mov	x1, #12
	mov	x8, #129
	svc	#0
	cmp	x0, #0
	b.ne	fail
	mov	x22, #6
	mov	x0, #1
	adrp	x1, set
	add	x1, x1, :lo12:set
	mov	x2, #0
	mov	x3, #8
	mov	x8, #135
	svc	#0
	cmp	x0, #0
	b.ne	fail
	mov	x22, #21
	mov	x0, #0
	mov	x8, #93
	svc	#0
fail:	mov	x0, x22
	mov	x8, #93
	svc	#0

handler:	mov	x0, #1
	adrp	x1, line
	add	x1, x1, :lo12:line
	mov	x2, #8
	mov	x8, #64
	svc	#0
	ret

	.data
	.p2align 3
first:	.quad	handler, 0x4, 0, 0x800
set:	.quad	0xa00
line:	.ascii	"handler\n"
mypid:	.quad	0
