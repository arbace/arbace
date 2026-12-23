# A static program for arm64 on the flat dialect (doc/core/SPEC.md §47.5): it sorts eight numbers with musl's qsort, writes each in decimal, and
# leaves with the count that its last write returns (musl's strlen of its text) as the status, by svc.
# exit: 15
# stdout: "-1000000\n-77\n-1\n0\n9\n42\n65536\n123456789012\nsorted by qsort"
# judge: cpu
# with: mach-arm64-musl.s
	.text
	.globl	_start
_start:
	mov	x29, #0
	adrp	x0, values
	add	x0, x0, :lo12:values
	mov	x1, #8
	mov	x2, #8
	adrp	x3, compare
	add	x3, x3, :lo12:compare
	bl	qsort
	mov	x19, #0
1:	adrp	x0, values
	add	x0, x0, :lo12:values
	ldr	x0, [x0, x19, lsl #3]
	adrp	x1, line_end
	add	x1, x1, :lo12:line_end
	bl	decimal
	mov	x1, x0
	adrp	x2, line_end
	add	x2, x2, :lo12:line_end
	add	x2, x2, #1
	sub	x2, x2, x1
	mov	x0, #1
	mov	x8, #64
	svc	#0
	add	x19, x19, #1
	cmp	x19, #8
	b.lo	1b
	adrp	x0, text
	add	x0, x0, :lo12:text
	bl	strlen
	mov	x2, x0
	adrp	x1, text
	add	x1, x1, :lo12:text
	mov	x0, #1
	mov	x8, #64
	svc	#0
	mov	x8, #94
	svc	#0
	brk	#0
compare:
	ldr	x8, [x0]
	ldr	x9, [x1]
	cmp	x8, x9
	cset	w0, gt
	csinv	w0, w0, wzr, ge
	ret
# x0 in decimal, its last digit before x1; the first byte in x0
decimal:
	mov	x2, x0
	cmp	x0, #0
	cneg	x3, x0, lt
	mov	x4, #10
1:	udiv	x5, x3, x4
	msub	x6, x5, x4, x3
	add	w6, w6, #48
	strb	w6, [x1, #-1]!
	mov	x3, x5
	cbnz	x3, 1b
	tbz	x2, #63, 2f
	mov	w6, #45
	strb	w6, [x1, #-1]!
2:	mov	x0, x1
	ret
	.section	.rodata
text:	.asciz	"sorted by qsort"
	.data
	.p2align	3
values:	.xword	42, -77, 123456789012, 0, -1, 65536, -1000000, 9
line:	.skip	24
line_end:
	.byte	10
