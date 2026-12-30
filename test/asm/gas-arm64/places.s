// The frame's directives that say no instruction of the table, but a place: .cfi_signal_frame and .cfi_return_column behind an instruction are where
// the table goes on. Arbace's own, EPL-1.0.
	.text
late:	.cfi_startproc
	sub sp, sp, #48
	.cfi_signal_frame
	str x30, [sp]
	.cfi_def_cfa_offset 48
	nop
	.cfi_return_column 17
	nop
	nop
	.cfi_offset 30, -48
	nop
	.cfi_return_column 30
	ret
	.cfi_endproc
early:	.cfi_startproc
	.cfi_return_column 30
	.cfi_def_cfa_offset 16
	nop
	.cfi_remember_state
	.cfi_signal_frame
	.cfi_restore_state
	ret
	.cfi_endproc
again:	.cfi_startproc
	.cfi_def_cfa_offset 16
	nop
	.cfi_return_column 30
	.cfi_return_column 30
	.rept 70
	nop
	.endr
	.cfi_return_column 30
	ret
	.cfi_endproc
