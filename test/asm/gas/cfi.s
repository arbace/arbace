# (kasm-1226) .cfi's frames as gas writes them
	.text
f:	.cfi_startproc
	push %rbp
	.cfi_def_cfa_offset 16
	.cfi_offset %rbp, -16
	mov %rsp, %rbp
	.cfi_def_cfa_register %rbp
	.fill 70,1,0x90
	.cfi_remember_state
	pop %rbp
	.cfi_restore %rbp
	.cfi_def_cfa %rsp, 8
	ret
	.cfi_restore_state
	.fill 300,1,0x90
	.cfi_adjust_cfa_offset 8
	.cfi_escape 0x0f, 0x01, 0x02
	.cfi_undefined %rbx
	.cfi_same_value %r12
	.cfi_register %r13, %rax
	.cfi_rel_offset %r14, 8
	ret
	.cfi_endproc
	.globl g
g:	.cfi_startproc
	.cfi_personality 0x9b, pers
	.cfi_lsda 0x1b, lsda
	ret
	.cfi_endproc
	.section .o,"ax"
	.cfi_startproc simple
	.cfi_signal_frame
	.cfi_def_cfa %rsp, 8
	ret
	.cfi_endproc
# the first instructions of a frame are its CIE's; one that starts alike shares it
	.text
	.cfi_startproc
	.cfi_def_cfa_offset 16
	ret
	.cfi_offset %rbx, -16
	ret
	.cfi_endproc
	.cfi_startproc
	.cfi_def_cfa_offset 16
	ret
	.cfi_adjust_cfa_offset 8
	ret
	.cfi_endproc
	.cfi_startproc
	.cfi_remember_state
	ret
	.cfi_endproc
	.cfi_startproc
	.cfi_def_cfa_offset 24
	ret
	.cfi_endproc
	.cfi_startproc
	ret
	.cfi_endproc
	.cfi_startproc
	.cfi_return_column %rax
	.cfi_val_offset %rcx, -24
	ret
	.cfi_endproc
	.cfi_startproc
	.cfi_return_column %rax
	.cfi_val_offset %rcx, -24
	ret
	.cfi_endproc
	.cfi_startproc
	.cfi_escape 0x2e, 0x10
	ret
	.cfi_endproc
# which instructions end a CIE's, and which frames it then serves (a return column a group)
	.macro frame ra, more:vararg
	.cfi_startproc
	.cfi_return_column \ra
	.irp i, \more
	.if \i == 1
	.cfi_def_cfa_offset 16
	.elseif \i == 2
	.cfi_offset %rbx, -24
	.elseif \i == 3
	.cfi_escape 0x2e, 0x10
	.elseif \i == 4
	.cfi_remember_state
	.elseif \i == 5
	nop
	.elseif \i == 6
	.cfi_undefined %rcx
	.elseif \i == 7
	.cfi_restore %rcx
	.elseif \i == 8
	.cfi_same_value %rcx
	.elseif \i == 9
	.cfi_register %rcx, %rdx
	.elseif \i == 10
	.cfi_def_cfa_register %rbp
	.elseif \i == 11
	.cfi_def_cfa %rbp, 24
	.elseif \i == 12
	.cfi_rel_offset %rbx, 8
	.elseif \i == 13
	.cfi_val_offset %rbx, -24
	.elseif \i == 14
	.cfi_adjust_cfa_offset 8
	.elseif \i == 15
	.cfi_escape 0x0f, 0x01, 0x02
	.elseif \i == 16
	.cfi_restore_state
	.endif
	.endr
	ret
	.cfi_endproc
	.endm
	frame 1, 1, 2, 3, 2
	frame 1, 1, 2
	frame 1, 1, 2, 5, 3
	frame 1, 1, 5, 2
	frame 1, 1, 2, 6
	frame 2, 1, 4, 2
	frame 2, 1
	frame 2, 1, 2
	frame 3, 3, 1
	frame 3, 1
	frame 4, 6, 7, 8, 9, 10, 11
	frame 4, 6, 7, 8, 9, 10, 11, 2
	frame 4, 6, 7, 8, 9, 10
	frame 5, 5, 11, 2
	frame 5, 11, 2
# each of the others alone before an instruction that stays with it or not
	frame 6, 2, 1
	frame 7, 3, 1
	frame 8, 4, 1
	frame 9, 6, 1
	frame 10, 7, 1
	frame 11, 8, 1
	frame 12, 9, 1
	frame 13, 10, 1
	frame 14, 12, 1
	frame 15, 13, 1
	frame 16, 14, 1
	frame 17, 15, 1
# two that would serve: the one of more instructions, made first or last
	frame 32, 1, 2
	frame 32, 5, 1
	frame 32, 1, 2, 6
	frame 33, 5, 1
	frame 33, 1, 2
	frame 33, 1, 2, 6
	frame 34, 4, 14, 16, 5, 14
