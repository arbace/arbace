# 32-bit code (doc/asm/KERNEL-EMU-SURVEY.md, KE7): from long mode into a 32-bit code segment, what its bytes mean otherwise there, an exception
# taken from it, paging and long mode off and on again, and back. Each result is a word of `out`, printed at the end.
# with: lib/pc.s
# stdout: " 0000000000000008 0000000080000000 0000000000000894 00000000ffffffff\n"
# stdout: " 00000000fffffffe 0000000000000004 0000000000000000 0000000022222225\n"
# stdout: " 0000000000000000 0000000022222222 0000000000000000 0000000000000047\n"
# stdout: " 0000000000000000 000000000000ffff 0000000000000008 0000000000000100\n"
# stdout: " 0000000000000000 0000000000000020 000000000000008b 0000000000000500\n"
# stdout: " 0000000000000006 0000000000000000\n"
# stdout: "end\n"
	.globl	_start
	.text
_start:
	call	pc_init
	sgdt	old(%rip)
	mov	%rsp, keep(%rip)
	lgdt	own_gdtr(%rip)
	pushq	$0x08
	lea	narrow(%rip), %rax
	push	%rax
	lretq

	.code32
narrow:
	mov	$out, %edi
	mov	%cs, %eax
	stosl					# 8
	mov	$0x7fffffff, %eax
	inc	%eax				# one byte, a prefix of 64-bit code
	pushf
	stosl					# 80000000
	pop	%eax
	and	$0x8d5, %eax
	stosl					# OF, SF, AF, PF: 894
	xor	%eax, %eax
	dec	%eax
	stosl					# ffffffff
	mov	%esp, %ecx
	pushl	$-2
	sub	%esp, %ecx
	pop	%eax
	stosl					# fffffffe
	mov	%ecx, %eax
	stosl					# a word of the stack: 4
	call	1f
1:	pop	%eax
	sub	$1b, %eax
	stosl					# 0
	mov	%esp, %ebx
	pushl	$3
	pushl	words+4				# an address without a base
	mov	$add, %edx
	call	*%edx
	stosl					# 3 + 22222222
	mov	%ebx, %eax
	sub	%esp, %eax
	stosl					# ret $8 took its arguments: 0
	mov	$0xfffffffc, %ecx
	mov	$2, %edx
	mov	words(%ecx,%edx,4), %eax	# the address wraps at 4 GiB
	stosl					# 22222222
	mov	%esp, %ebx
	push	%ebp
	mov	%esp, %ebp
	sub	$64, %esp
	leave
	mov	%ebx, %eax
	sub	%esp, %eax
	stosl					# 0
	mov	$1, %edx
	jmp	*places(,%edx,4)
2:	ud2
3:	pushl	$0x47
	popf
	pushf
	pop	%eax
	stosl					# CF, PF and ZF, and bit 1, which is always set: 47
	movl	$-1, area+4
	sgdt	area
	mov	area+2, %eax
	sub	$own_gdt, %eax
	stosl					# 0
	movzwl	area+6, %eax
	stosl					# the base has four bytes: ffff
	movl	$4f, resume
	ud2
4:	mov	%cs, %eax
	stosl					# back in the 32-bit segment: 8

	mov	%cr0, %eax			# paging off, and long mode with it
	and	$0x7fffffff, %eax
	mov	%eax, %cr0
	mov	$0xc0000080, %ecx
	rdmsr
	stosl					# LME alone: 100
	and	$~0x100, %eax
	wrmsr
	mov	%cr4, %eax
	and	$~0x20, %eax
	mov	%eax, %cr4
	mov	%cr4, %eax
	stosl					# 0
	xor	%eax, %eax
	lldt	%ax
	mov	$0x20, %eax			# a TSS whose descriptor has eight bytes
	ltr	%ax
	str	%eax
	stosl					# 20
	movzbl	own_gdt+0x25, %eax
	stosl					# busy now: 8b
	mov	%cr4, %eax			# and on again
	or	$0x20, %eax
	mov	%eax, %cr4
	mov	$0xc0000080, %ecx
	rdmsr
	or	$0x100, %eax
	wrmsr
	mov	%cr0, %eax
	or	$0x80000000, %eax
	mov	%eax, %cr0
	rdmsr
	stosl					# LME and LMA: 500
	pushl	$0x10
	pushl	$wide
	lret

add:	mov	4(%esp), %eax
	add	8(%esp), %eax
	ret	$8

	.code64
wide:
	mov	keep(%rip), %rsp
	lgdt	old(%rip)
	movb	$0x89, gdt+0x45(%rip)
	mov	$0x40, %eax
	ltr	%ax
	lea	out(%rip), %rbx
	mov	$5, %ebp			# lines of four words
5:	mov	$4, %ecx
6:	mov	(%rbx), %edi
	call	hex
	add	$4, %rbx
	dec	%ecx
	jnz	6b
	call	nl
	dec	%ebp
	jnz	5b
	call	note				# the ud2: vector 6
	jmp	finish

	.data
	.p2align 4
own_gdt:
	.quad	0
	.quad	0x00cf9b000000ffff		# 0x08: 32-bit code
	.quad	0x00af9b000000ffff		# 0x10
	.quad	0x00cf93000000ffff		# 0x18
	.quad	0x0000890000000067		# 0x20: a TSS at 0
own_end:
own_gdtr:
	.word	own_end-own_gdt-1
	.quad	own_gdt
	.p2align 4
words:	.long	0x11111111, 0x22222222, 0x33333333
places:	.long	2b, 3b
	.bss
	.p2align 4
out:	.skip	128
area:	.skip	16
old:	.skip	16
keep:	.skip	8
