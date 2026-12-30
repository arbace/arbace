// gas: --gdwarf-5
// Frames counted in instructions, and the mark within the first CIE. Arbace's own, EPL-1.0.
f:	.cfi_startproc
	stp x29, x30, [sp, #-32]!
	.cfi_def_cfa_offset 32
	.cfi_offset 29, -32
	.cfi_offset 30, -24
	.rept 70
	nop
	.endr
	ldp x29, x30, [sp], #32
	.cfi_restore 29
	.cfi_restore 30
	.cfi_def_cfa_offset 0
	ret
	.cfi_endproc
g:	.cfi_startproc
	.cfi_signal_frame
	hint #25
	.cfi_negate_ra_state
	nop
	.cfi_endproc
	.byte 1
	.balign 8
	nop
