# (kasm-1226) an instruction of a 32-bit object says nothing, one of SSE does
# gas: --32
f:	push %ebp
	call f
	call g
	jmp g
	mov $f, %eax
	mov f, %eax
	cmove %eax, %ebx
	movaps %xmm0, %xmm1
	lahf
	vpaddd %ymm0, %ymm1, %ymm2
	lcall $8, $g
	ljmp $8, $2f
	.code16
2:	mov %cr0, %eax
	mov $f, %ax
	call f
	jmp g
	ljmpl $8, $f
	ljmpw $8, $f
	movl f, %eax
	movw %ax, %ds
	rep movsl
	lgdtl g
	int $0x10
	.code64
	mov %rax, %rbx
	lea f(%rip), %rax
	.data
	.long f, g, g-., f-.
	.word f, g
	.byte g
