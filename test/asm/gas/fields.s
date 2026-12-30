# (kernel-obj-read-1226) which fields ask by its name for a global name that is assigned a number later; a local one is its number everywhere, but a
# call before the assignment keeps the relocation of a call by the linkage table, without a symbol
	.text
	movl	$nine, %eax
	movq	$nine, %rax
	movb	$nine, %al
	addl	$nine, %ecx
	addq	$nine, %rcx
	pushq	$nine
	imull	$nine, %ecx, %edx
	shll	$nine, %ecx
	int	$nine
	movq	nine(%rbx), %rax
	movq	nine, %rax
	leaq	nine(%rip), %rax
	call	nine
	jmp	nine
	je	nine
	call	local
	jmp	local
	movl	$local, %eax
	addl	$local, %ecx
	pushq	$local
	movq	local(%rbx), %rax
	.data
	.quad	nine + 1, nine - local, nine + local, nine + two, nine - two, -nine
	.long	nine - ., 1 - nine
	.byte	local
	.weak	.Lunused
	.globl	.Lplain
	.globl	nine, two
nine = 9
two = 2
local = 7
