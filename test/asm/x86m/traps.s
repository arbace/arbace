# Exceptions through the IDT (doc/asm/KERNEL-EMU-SURVEY.md, KE1): what each fault pushes, where the handler returns, the interrupt
# stack table, the gates' privilege; each line the vector and the error code.
# with: lib/pc.s
# stdout: "divide 0000000000000000 0000000000000000\n"
# stdout: "ud2 0000000000000006 0000000000000000\n"
# stdout: "address 000000000000000d 0000000000000000\n"
# stdout: "address2 000000000000000d 0000000000000000\n"
# stdout: "stack 000000000000000c 0000000000000000\n"
# stdout: "push 000000000000000c 0000000000000000\n"
# stdout: "jump 000000000000000d 0000000000000000\n"
# stdout: "selector 000000000000000d 0000000000001000\n"
# stdout: "present 000000000000000b 0000000000000050\n"
# stdout: "system 000000000000000d 0000000000000040\n"
# stdout: "busy 000000000000000d 0000000000000040\n"
# stdout: "base 000000000000000d 0000000000000000\n"
# stdout: "aligned 000000000000000d 0000000000000000\n"
# stdout: "ring3 000000000000000d 0000000000000010\n"
# stdout: "ring0 000000000000000d 0000000000000030\n"
# stdout: "far 000000000000000d 0000000000000030\n"
# stdout: "absent 000000000000000b 0000000000000060\n"
# stdout: "int3 0000000000000000 0000000000000003 0000000000000000\n"
# stdout: "int80 0000000000000000 0000000000000080 0000000000000000\n"
# stdout: "frame 0000000000000008 0000000000000000 0000000000000018 0000000000000010\n"
# stdout: "ist 0000000000000048\n"
# stdout: "gate 0000000000000000 0000000000000200\n"
# stdout: "end\n"
	.globl	_start
	.text
	.macro	try text, at
	lea	\at(%rip), %rax
	mov	%rax, resume(%rip)
	lea	\text(%rip), %rdi
	call	say
	.endm
_start:
	call	pc_init
	try	t_div, 1f
	xor	%ecx, %ecx
	mov	$7, %eax
	xor	%edx, %edx
	div	%ecx
1:	call	note
	try	t_ud, 1f
	ud2
1:	call	note
	try	t_gpaddr, 1f
	movabs	$0x8000000000000000, %rcx
	mov	(%rcx), %al
1:	call	note
	try	t_gpss, 1f			# the address not canonical through a push
	mov	%rsp, %r15
	movabs	$0x0000800000000008, %rcx
	mov	%rcx, %rbx
	xchg	%rbx, %r14
	mov	(%r14), %rax
1:	mov	%r15, %rsp
	call	note
	try	t_stack, 1f			# through the stack segment: #SS
	mov	%rbp, %r14
	movabs	$0x0000900000000000, %rbp
	mov	8(%rbp), %rax
1:	mov	%r14, %rbp
	call	note
	try	t_push, 1f			# whose handler needs a stack of its own
	movb	$1, idt+12*16+4(%rip)
	movabs	$0x0000800000000008, %rsp
	push	%rax
1:	mov	%r15, %rsp
	call	note
	try	t_jump, 1f
	movabs	$0x0000900000000000, %rax
	jmp	*%rax
1:	call	note
	try	t_seg, 1f			# a selector beyond the table
	mov	$0x1000, %ecx
	mov	%ecx, %ds
1:	call	note
	try	t_np, 1f			# a descriptor not present
	mov	$0x50, %ecx
	mov	%ecx, %es
1:	call	note
	try	t_code, 1f			# the TSS as a data segment
	mov	$0x40, %ecx
	mov	%ecx, %es
1:	call	note
	try	t_ltr, 1f			# a TSS that is busy
	mov	$0x40, %ecx
	ltr	%cx
1:	call	note
	try	t_msr, 1f			# a base that is not canonical
	mov	$0xc0000100, %ecx
	xor	%eax, %eax
	mov	$0x12345678, %edx
	wrmsr
1:	call	note
	try	t_mova, 1f			# a misaligned vector
	mov	%cr4, %rax
	or	$0x600, %rax
	mov	%rax, %cr4
	lea	seen+1(%rip), %rcx
	movaps	(%rcx), %xmm0
1:	call	note
	try	t_ring3, 1f			# a return to a program in the kernel's own code segment
	mov	%rsp, %r15
	pushq	$0x2b
	push	%r15
	pushq	$2
	pushq	$0x13
	push	%rax
	iretq
1:	mov	%r15, %rsp
	call	note
	try	t_ring0, 1f			# and one to the kernel in a program's
	pushq	$0x18
	push	%r15
	pushq	$2
	pushq	$0x30
	push	%rax
	iretq
1:	mov	%r15, %rsp
	call	note
	try	t_far, 1f
	pushq	$0x30
	push	%rax
	lretq
1:	mov	%r15, %rsp
	call	note
	try	t_absent, 1f			# a code segment not present
	movabs	$0x00af1b000000ffff, %rcx
	mov	%rcx, gdt_ldt(%rip)
	pushq	$0x60
	push	%rax
	lretq
1:	mov	%r15, %rsp
	call	note

	lea	t_int3(%rip), %rdi		# a trap: the handler returns after it
	call	say
	int3
after3:	mov	seen+16(%rip), %rdi
	lea	after3(%rip), %rax
	sub	%rax, %rdi
	call	hex
	call	note
	lea	t_int80(%rip), %rdi
	call	say
	int	$0x80
after80:
	mov	seen+16(%rip), %rdi
	lea	after80(%rip), %rax
	sub	%rax, %rdi
	call	hex
	call	note

	# the frame: the stack made a multiple of 16, the flags with IF off in the handler, SS and RSP as they were
	lea	t_frame(%rip), %rdi
	call	say
	mov	%rsp, %rbx
	sub	$8, %rsp
	mov	%rsp, %r12
	pushfq
	pop	%r13
	int3
	mov	seen+56(%rip), %rdi
	and	$15, %edi
	call	hex
	mov	seen+40(%rip), %rdi
	sub	%r12, %rdi
	call	hex
	mov	seen+48(%rip), %rdi
	call	hex
	mov	seen+24(%rip), %rdi
	call	hex
	mov	%rbx, %rsp
	call	nl
	movq	$0xffff, seen(%rip)

	# the interrupt stack table's stack
	lea	t_ist(%rip), %rdi
	call	say
	movb	$1, idt+3*16+4(%rip)
	int3
	lea	ist_top(%rip), %rdi
	sub	seen+56(%rip), %rdi
	call	hex
	call	nl
	movb	$0, idt+3*16+4(%rip)

	# a trap gate keeps IF, an interrupt gate clears it
	lea	t_gate(%rip), %rdi
	call	say
	lea	flags_hook(%rip), %rax
	mov	%rax, hook(%rip)
	mov	$0xff, %al			# nothing may interrupt: both controllers masked
	out	%al, $0x21
	out	%al, $0xa1
	sti
	int3
	movb	$0x8f, idt+3*16+5(%rip)
	int3
	cli
	movb	$0x8e, idt+3*16+5(%rip)
	movq	$0, hook(%rip)
	call	nl
	call	finish

flags_hook:
	push	%rdi
	pushfq
	pop	%rdi
	and	$0x200, %edi
	call	hex
	pop	%rdi
	ret

	.section .rodata
t_div:	.asciz "divide"
t_ud:	.asciz "ud2"
t_gpaddr: .asciz "address"
t_gpss:	.asciz "address2"
t_stack: .asciz "stack"
t_push:	.asciz "push"
t_jump:	.asciz "jump"
t_seg:	.asciz "selector"
t_np:	.asciz "present"
t_code:	.asciz "system"
t_ltr:	.asciz "busy"
t_msr:	.asciz "base"
t_mova:	.asciz "aligned"
t_ring3: .asciz "ring3"
t_ring0: .asciz "ring0"
t_far:	.asciz "far"
t_absent: .asciz "absent"
t_int3:	.asciz "int3"
t_int80: .asciz "int80"
t_frame: .asciz "frame"
t_ist:	.asciz "ist"
t_gate:	.asciz "gate"
