# a64i's program (arm64-ordinary-1225): labels named as a condition, a barrier option or a system register is (hs, lo, eq, ge,
# ish, nzcv) are labels where an instruction takes a label or an expression: adrp and add :lo12:, adr, ldr of a literal, bl, b
# and cbz; the same words in csel, cset, dmb and mrs are still a condition, a barrier and a system register. Before the cure the
# eval kept every such word bare (`(adrp (reg x9) hs)`), and a64i stopped with SIGILL at the first ("not a value: hs")
# with: lib/out.s
# exit: 0
# stdout: "0000000000001234\n"
# stdout: "0000000000000055\n"
# stdout: "1122334455667788\n"
# stdout: "0000000000000007\n"
# stdout: "0000000000000001\n"
# stdout: "0000000000000000\n"
# stdout: "0000000000000003\n"
# stdout: "0000000060000000\n"
	.text
	.globl	_start
_start:
	adrp	x9, hs
	add	x9, x9, :lo12:hs
	ldrh	w0, [x9]
	bl	put_hex
	adr	x1, lo
	ldrb	w0, [x1]
	bl	put_hex
	ldr	x0, eq
	bl	put_hex
	bl	ge
	bl	put_hex
	mov	x2, #5
	cmp	x2, #3
	cset	x0, hs
	bl	put_hex
	csel	x0, xzr, x2, lo
	cmp	x2, #3
	csel	x0, xzr, x2, hs
	bl	put_hex
	mov	x0, #0
	cbz	x0, ish
	mov	x0, #99
ish:	add	x0, x0, #3
	dmb	ish
	bl	put_hex
	cmp	x2, x2
	mrs	x0, nzcv
	bl	put_hex
	b	nzcv
	mov	x0, #1
nzcv:	bl	exit0
ge:	mov	x0, #7
	ret
lo:	.byte	0x55, 0, 0, 0
	.p2align 3
eq:	.quad	0x1122334455667788
	.section .rodata
	.p2align 1
hs:	.hword	0x1234
