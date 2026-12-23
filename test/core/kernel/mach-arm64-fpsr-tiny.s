# crs23-fpsr (doc/core/SPEC.md §47.12): (1 - 2^-27) 2^-511 times (1 + 2^-27) 2^-511 is (1 - 2^-54) times the least normal, exactly; it
# rounds to the least normal, inexact. arm64 detects tininess before rounding, so UFC (bit 3) is set with IXC (bit 4): exit 24 (x86 and
# RISC-V detect it after rounding: 16, the control :tiny-after).
# exit: 24
	.text
	.globl	_start
_start:	msr	fpsr, xzr
	movz	x0, #0x1fff, lsl #48
	movk	x0, #0xffff, lsl #32
	movk	x0, #0xfc00, lsl #16
	fmov	d0, x0
	movz	x1, #0x2000, lsl #48
	movk	x1, #0x0200, lsl #16
	fmov	d1, x1
	fmul	d2, d0, d1
	mrs	x0, fpsr
	and	x0, x0, #0x1f
	mov	x8, #93
	svc	#0
