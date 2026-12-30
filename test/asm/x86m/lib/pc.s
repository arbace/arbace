# x86m's small kernels' common part (doc/asm/KERNEL-EMU-SURVEY.md, KE1), of our own writing; linked by the programs that name it
# (`# with: lib/pc.s`). The loader's state on entry: long mode, the first 4 GiB mapped as they are by pages of 2 MiB, interrupts off.
#   pc_init            a GDT (0x10 kernel code, 0x18 kernel data, 0x28 user data, 0x30 user code, 0x40 the TSS) and an IDT of 256 gates; every
#                      handler notes the exception in `seen` and goes on at `resume` when that is not 0, else where it was
#   resume, hook, seen the place to go on at; a routine called by every handler (rax the vector); the last exception's vector, error code,
#                      rip, cs, flags, rsp, ss, the handler's stack and cr2
#   say(rdi)           a string on the serial line, up to its 0
#   hex(rdi)           a space and 16 digits
#   nl                 a line's end
#   note               the last exception: its vector, error code, and cr2 for a page fault; then `seen` is empty (vector 0xffff)
#   finish             the line "end", then halted for good
# say, hex, nl and note keep every register.
	.text
	.globl	pc_init
pc_init:
	lgdt	gdtr(%rip)
	mov	$0x18, %eax
	mov	%eax, %ds
	mov	%eax, %es
	mov	%eax, %ss
	xor	%eax, %eax
	mov	%eax, %fs
	mov	%eax, %gs
	pop	%rax
	pushq	$0x10
	push	%rax
	lea	1f(%rip), %rax
	pushq	$0x10
	push	%rax
	lretq
1:	lea	tss(%rip), %rax			# the TSS's descriptor, whose base is an address
	lea	gdt_tss(%rip), %rdi
	mov	%ax, 2(%rdi)
	shr	$16, %rax
	mov	%al, 4(%rdi)
	mov	%ah, 7(%rdi)
	shr	$16, %rax
	mov	%eax, 8(%rdi)
	lea	trap_top(%rip), %rax
	mov	%rax, tss+4(%rip)		# rsp0
	lea	ist_top(%rip), %rax
	mov	%rax, tss+36(%rip)		# ist1
	mov	$0x40, %eax
	ltr	%ax
	lea	stubs(%rip), %rax
	lea	idt(%rip), %rdi
	mov	$256, %ecx
2:	mov	%rax, %rdx
	mov	%dx, (%rdi)
	movw	$0x10, 2(%rdi)
	movw	$0x8e00, 4(%rdi)
	shr	$16, %rdx
	mov	%dx, 6(%rdi)
	shr	$16, %rdx
	mov	%rdx, 8(%rdi)
	add	$16, %rax
	add	$16, %rdi
	dec	%ecx
	jnz	2b
	lidt	idtr(%rip)
	movq	$0xffff, seen(%rip)
	ret					# to the caller: its address and 0x10 were pushed for a far return

	.p2align 4
stubs:
	vec = 0
	.rept 256
	.p2align 4
	.if (vec == 8) || (vec == 10) || (vec == 11) || (vec == 12) || (vec == 13) || (vec == 14) || (vec == 17)
	.else
	pushq	$0
	.endif
	pushq	$vec
	jmp	common
	vec = vec + 1
	.endr

common:						# (rsp): vector, error, rip, cs, flags, rsp, ss
	push	%rax
	push	%rcx
	mov	16(%rsp), %rax
	mov	%rax, seen(%rip)
	mov	24(%rsp), %rcx
	mov	%rcx, seen+8(%rip)
	mov	32(%rsp), %rcx
	mov	%rcx, seen+16(%rip)
	mov	40(%rsp), %rcx
	mov	%rcx, seen+24(%rip)
	mov	48(%rsp), %rcx
	mov	%rcx, seen+32(%rip)
	mov	56(%rsp), %rcx
	mov	%rcx, seen+40(%rip)
	mov	64(%rsp), %rcx
	mov	%rcx, seen+48(%rip)
	mov	%rsp, seen+56(%rip)
	mov	%cr2, %rcx
	mov	%rcx, seen+64(%rip)
	mov	hook(%rip), %rcx
	test	%rcx, %rcx
	jz	1f
	call	*%rcx				# rax the vector; keeps all but rax and rcx
1:	mov	resume(%rip), %rcx
	test	%rcx, %rcx
	jz	2f
	mov	%rcx, 32(%rsp)
	movq	$0, resume(%rip)
2:	pop	%rcx
	pop	%rax
	add	$16, %rsp
	iretq

	.globl	say
say:	push	%rax
	push	%rdx
	push	%rdi
	mov	$0x3f8, %edx
1:	mov	(%rdi), %al
	test	%al, %al
	jz	2f
	out	%al, %dx
	inc	%rdi
	jmp	1b
2:	pop	%rdi
	pop	%rdx
	pop	%rax
	ret

	.globl	hex
hex:	push	%rax
	push	%rcx
	push	%rdx
	push	%rdi
	mov	$0x3f8, %edx
	mov	$' ', %al
	out	%al, %dx
	mov	$16, %ecx
1:	rol	$4, %rdi
	mov	%edi, %eax
	and	$15, %eax
	add	$'0', %eax
	cmp	$'9', %eax
	jbe	2f
	add	$39, %eax
2:	out	%al, %dx
	dec	%ecx
	jnz	1b
	pop	%rdi
	pop	%rdx
	pop	%rcx
	pop	%rax
	ret

	.globl	nl
nl:	push	%rax
	push	%rdx
	mov	$0x3f8, %edx
	mov	$10, %al
	out	%al, %dx
	pop	%rdx
	pop	%rax
	ret

	.globl	note
note:	push	%rdi
	mov	seen(%rip), %rdi
	call	hex
	cmp	$0xffff, %edi
	je	1f
	mov	seen+8(%rip), %rdi
	call	hex
	cmpq	$14, seen(%rip)
	jne	1f
	mov	seen+64(%rip), %rdi
	call	hex
1:	call	nl
	movq	$0xffff, seen(%rip)
	pop	%rdi
	ret

	.globl	finish
finish:	lea	ended(%rip), %rdi
	call	say
	cli
1:	hlt
	jmp	1b

	.section .rodata
ended:	.asciz "end\n"

	.data
	.p2align 4
	.globl	gdt, gdt_end
gdt:	.quad	0, 0
	.quad	0x00af9b000000ffff		# 0x10
	.quad	0x00cf93000000ffff		# 0x18
	.quad	0				# 0x20: user 32-bit code, none
	.quad	0x00cff3000000ffff		# 0x28
	.quad	0x00affb000000ffff		# 0x30
	.quad	0
	.globl	gdt_tss
gdt_tss:
	.quad	0x0000890000000067, 0		# 0x40
	.quad	0x00cf13000000ffff		# 0x50: a data segment not present
	.quad	0
	.globl	gdt_ldt
gdt_ldt:
	.quad	0, 0				# 0x60: an LDT, a program's to fill
gdt_end:
	.globl	gdtr
gdtr:	.word	gdt_end - gdt - 1
	.quad	gdt
	.globl	idtr
idtr:	.word	4095
	.quad	idt
	.globl	resume, hook, seen
	.p2align 3
resume:	.quad	0
hook:	.quad	0
seen:	.fill	9, 8, 0
	.globl	tss
	.p2align 4
tss:	.fill	102, 1, 0
	.word	104				# the ports' bitmap, beyond the limit until a program moves it: every port refused
	.fill	129, 1, 0xff

	.bss
	.p2align 12
	.globl	idt
idt:	.skip	4096
	.skip	4096
	.globl	trap_top
trap_top:
	.skip	4096
	.globl	ist_top
ist_top:
