# Two builds of a kernel with one program that waits by its own work (doc/asm/KERNEL-EMU-SURVEY.md, the forced tick), of our own writing. The program
# calls the kernel again and again for nothing the machine is asked for, until the timer has come, and says how often it called; three times. Between
# its calls the two kernels need other numbers of instructions, so its time may follow its own alone. bin/repr-asm x86m-check makes the builds:
#   a  a call takes few instructions
#   b  a call takes some hundred more, and a linker's mark, global and without a size, stands where the kernel's entry begins: the same
#   c  b, but the program does one instruction more between two calls: another number of calls
# with: lib/pc.s
	.globl	_start
	.text
	.set	APIC, 0xfee00000
	.type	_start, @function
_start:
	call	pc_init
	lea	tick(%rip), %rax
	mov	%rax, hook(%rip)
	mov	%cr3, %rax			# the 2 MiB at 0x200000 the program's too
	orq	$4, (%rax)
	mov	(%rax), %rbx
	and	$~0xfff, %rbx
	orq	$4, (%rbx)
	mov	(%rbx), %rbx
	and	$~0xfff, %rbx
	orq	$4, 8(%rbx)
	mov	%cr3, %rax
	mov	%rax, %cr3
	mov	$0xc0000080, %ecx
	rdmsr
	or	$1, %eax			# syscall on
	wrmsr
	mov	$0xc0000081, %ecx
	xor	%eax, %eax
	mov	$0x00230010, %edx
	wrmsr
	mov	$0xc0000082, %ecx
	lea	entry(%rip), %rax
	xor	%edx, %edx
	wrmsr
	mov	$0xc0000084, %ecx
	mov	$0x601, %eax			# no interrupt in a call
	xor	%edx, %edx
	wrmsr
	mov	$APIC, %ebx			# the local APIC's timer, again and again
	movl	$0x1ff, 0xf0(%rbx)
	movl	$0xb, 0x3e0(%rbx)
	movl	$0x200ec, 0x320(%rbx)
	movl	$1000000, 0x380(%rbx)
	pushq	$0x2b
	lea	ustack_top(%rip), %rax
	push	%rax
	pushq	$0x202
	pushq	$0x33
	lea	program(%rip), %rax
	push	%rax
	iretq
	.size	_start, .-_start

	.type	tick, @function
tick:	incl	count(%rip)
	mov	$APIC, %eax
	movl	$0, 0xb0(%rax)
	ret
	.size	tick, .-tick

#bc|	.globl	last_text_end
#bc|last_text_end:
	.type	entry, @function
entry:	# rax 0: nothing; 1: hex rdi and a line's end; 2: finish
	mov	%rsp, ustack(%rip)
	lea	kstack_top(%rip), %rsp
	push	%rcx
	push	%r11
	cmp	$1, %eax
	je	1f
	ja	finish
#bc|	mov	$300, %ecx
#bc|2:	dec	%ecx
#bc|	jnz	2b
	jmp	9f
1:	call	hex
	call	nl
9:	pop	%r11
	pop	%rcx
	mov	ustack(%rip), %rsp
	sysretq
	.size	entry, .-entry

program:
	mov	$3, %ebp
1:	mov	count(%rip), %r12d
	xor	%ebx, %ebx
2:	xor	%eax, %eax
	syscall
	inc	%ebx
#c|	nop
	cmp	count(%rip), %r12d
	je	2b
	mov	%ebx, %edi
	mov	$1, %eax
	syscall
	dec	%ebp
	jnz	1b
	mov	$2, %eax
	syscall

	.bss
	.p2align 4
ustack:	.skip	8
count:	.skip	8
	.skip	4096
ustack_top:
	.skip	4096
kstack_top:
