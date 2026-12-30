	.text
	.globl lib_b
	.type lib_b, @function
lib_b:
	.cfi_startproc
	pushq %rbx
	.cfi_def_cfa_offset 16
	.cfi_offset %rbx, -16
	call inside@PLT
	movdqa %xmm0, %xmm1
	popq %rbx
	.cfi_def_cfa_offset 8
	ret
	.cfi_endproc
	.size lib_b, .-lib_b
	.globl lib_data
	.type lib_data, @object
	.data
lib_data: .quad 7
	.size lib_data, 8
