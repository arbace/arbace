# gas: --64
# (asm-cures-1230) A symbol of STB_GNU_UNIQUE is the object's own to its calls, jumps and relocations, unless .weak or .globl names it too.
	.text
	.type	u, @gnu_unique_object
u:	ret
	call	u
	jmp	u
	.quad	u
	mov	$u, %rax
	.type	d, @gnu_unique_object
	.data
	.long	1
d:	.long	2
	.weak	w
	.type	w, @gnu_unique_object
w:	.long	3
	.text
	mov	d(%rip), %eax
	mov	w(%rip), %eax
	.long	d-., w-.
