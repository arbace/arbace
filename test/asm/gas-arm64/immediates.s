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
	mov w5, #-0x100000000
	mov w5, #0xffffffff
	mov w5, #0xffffffff00000001
	msr spsel, #1
	isb #3
	add x1, x1, #:tprel_hi12:elsewhere
	movk x0, #:prel_g1_nc:elsewhere
	movk x0, #:abs_g1:elsewhere
	movz x0, #:tprel_g1:elsewhere
	movn w0, #:dtprel_g0:elsewhere
	movz x0, #:gottprel_g1:elsewhere
