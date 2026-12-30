# (kasm-1226) a 32-bit object's frame
# gas: --32
	.cfi_startproc
	push %ebp
	.cfi_adjust_cfa_offset 4
	.cfi_rel_offset %ebp, 0
	pop %ebp
	.cfi_restore %ebp
	.cfi_adjust_cfa_offset -4
	ret
	.cfi_endproc
