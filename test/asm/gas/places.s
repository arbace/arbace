# the frame's directives that say no instruction of the table, but a place: .cfi_signal_frame and .cfi_return_column behind an instruction
# are where the table goes on
	.text
late:	.cfi_startproc
	sub $48, %rsp
	.cfi_signal_frame
	mov %rbx, (%rsp)
	.cfi_def_cfa_offset 56
	nop
	.cfi_return_column 6
	nop
	nop
	.cfi_offset %rbx, -56
	nop
	.cfi_return_column 16
	ret
	.cfi_endproc
early:	.cfi_startproc
	.cfi_return_column 16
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
	.cfi_return_column 16
	.cfi_return_column 16
	.rept 70
	nop
	.endr
	.cfi_return_column 16
	ret
	.cfi_endproc
