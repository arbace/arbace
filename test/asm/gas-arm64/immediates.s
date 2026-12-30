// Constant operands: 64 bits, `>>` without a sign; what is negative is taken from instead of added to. Arbace's own, EPL-1.0.
	cmp x0, #-16
	cmn w1, -1
	add x0, x1, #-4096
	adds w0, w1, #0x10 - 0x20
	sub sp, sp, #-16
	subs x0, x1, #-1
	add x0, x1, #0
	and x0, x1, #~0 << 34 & ~0 >> 8
	and w0, w1, #~1
	bic x0, x1, #7
	orr x0, x0, #(1 << 63)
	tst x0, #~(4096 - 1)
	mov x0, #-4 >> 60
	mov w1, #(1 << 31)
	movz x0, #:abs_g3:-5
	movz x0, #:abs_g1_s:-5
	movk x0, #:abs_g0_nc:-5
	ldr x0, [x1, #(1 << 3) * 2]
	prfm pldl1keep, [x0, #(2f - 1f) + 4]
1:	nop
2:	ldr x5, [x0, #(2b - 1b) * 2]
	.quad -1 >> 1
