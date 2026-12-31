# gas: --64
# (asm-cures-1230) An address of 32 bits, and lea's into a register of 32 or 16, has R_X86_64_32 where one extended by its sign has R_X86_64_32S.
	.text
	mov	far(%eax), %ecx
	mov	far(%r13d), %rcx
	lea	far(,%eax,4), %rcx
	vmovups	far(%eax), %xmm1
	addl	$near, far(%ecx)
	lea	far, %eax
	leal	far(%rax), %eax
	leaw	far(%rax,%rcx), %ax
	lea	far(%rax), %rax
	mov	far, %ecx
	mov	far(%rax,%rcx), %ecx
	addl	$near, far(%rax)
