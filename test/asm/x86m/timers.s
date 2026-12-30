# Interrupts and time (doc/asm/KERNEL-EMU-SURVEY.md, KE3): the 8254 through the 8259A, the local APIC's timer once, again and again and at a
# time of the time stamp counter's, KVM's clock page. Time is the count of instructions, so each number here is always the same; they are
# given in units coarse enough to say what they mean.
# with: lib/pc.s
# stdout: "8254 0000000000002634 0000000000000030\n"
# stdout: "once 000000000000098d 0000000000000000 00000000000000ec\n"
# stdout: "periodic 0000000000002635 00000000000000ec\n"
# stdout: "deadline 0000000000000bb8 0000000000000000 00000000000000ec\n"
# stdout: "sti 0000000000001000 0000000000000002 00000000000000ec\n"
# stdout: "clock 0000000000000000 00000000d15f52ce 00000000ffffffff 0000000000000000\n"
# stdout: "end\n"
	.globl	_start
	.text
	.set	APIC, 0xfee00000
	.macro	title text
	lea	\text(%rip), %rdi
	call	say
	.endm
	.macro	tsc r
	rdtsc
	shl	$32, %rdx
	or	%rdx, %rax
	mov	%rax, \r
	.endm
_start:
	call	pc_init
	lea	tick(%rip), %rax
	mov	%rax, hook(%rip)

	# both controllers at 0x30 and 0x38, line 0 alone; channel 0 at a rate of 1000 Hz
	mov	$0x11, %al
	out	%al, $0x20
	out	%al, $0xa0
	mov	$0x30, %al
	out	%al, $0x21
	mov	$0x38, %al
	out	%al, $0xa1
	mov	$4, %al
	out	%al, $0x21
	mov	$2, %al
	out	%al, $0xa1
	mov	$1, %al
	out	%al, $0x21
	out	%al, $0xa1
	mov	$0xfe, %al
	out	%al, $0x21
	mov	$0xff, %al
	out	%al, $0xa1
	mov	$0x34, %al
	out	%al, $0x43
	mov	$1193 & 0xff, %al
	out	%al, $0x40
	mov	$1193 >> 8, %al
	out	%al, $0x40
	title	t_pit
	call	five
	mov	$0xff, %al			# masked: no more of them
	out	%al, $0x21

	# the local APIC on, its timer once: 1000000 ticks of its clock by 1
	mov	$APIC, %ebx
	movl	$0x1ff, 0xf0(%rbx)
	movl	$0xb, 0x3e0(%rbx)
	title	t_once
	movl	$0xec, 0x320(%rbx)
	tsc	%r12
	movl	$1000000, 0x380(%rbx)
	sti
	hlt
	cli
	tsc	%rdi
	sub	%r12, %rdi
	call	thousands
	mov	0x390(%rbx), %edi		# run out: 0 left
	call	hex
	call	last
	title	t_period
	movl	$0x200ec, 0x320(%rbx)
	movl	$1000000, 0x380(%rbx)
	call	five
	movl	$0x100ec, 0x320(%rbx)
	title	t_deadline
	movl	$0x400ec, 0x320(%rbx)
	mfence
	tsc	%r12
	add	$3000000, %rax
	mov	%rax, %rdx
	shr	$32, %rdx
	mov	$0x6e0, %ecx
	wrmsr
	sti
	hlt
	cli
	tsc	%rdi
	sub	%r12, %rdi
	call	thousands
	mov	$0x6e0, %ecx			# disarmed
	rdmsr
	mov	%eax, %edi
	call	hex
	call	last

	# one already waiting: not between sti and the next instruction, but right after that
	title	t_shadow
	movl	$0x000ec, 0x320(%rbx)
	movl	$1, 0x380(%rbx)
	mov	$2000, %ecx
1:	dec	%ecx
	jnz	1b
	mov	0x270(%rbx), %edi		# in the request register, 0xe0-0xff
	call	hex
	xor	%edi, %edi
	sti
	inc	%edi
	inc	%edi
	cli
	mov	seen+16(%rip), %rax
	lea	1b(%rip), %rcx
	sub	%rcx, %rax
	call	hex
	call	last

	title	t_clock
	lea	clock+1(%rip), %rax
	xor	%edx, %edx
	mov	$0x4b564d01, %ecx
	wrmsr
	mov	clock(%rip), %edi		# an even version: not being written
	and	$1, %edi
	call	hex
	mov	clock+24(%rip), %edi
	call	hex
	movsbl	clock+28(%rip), %edi
	call	hex
	movzbl	clock+29(%rip), %edi
	call	hex
	call	nl
	call	finish

tick:	# rax the vector: counted, and its controller told
	incl	count(%rip)
	cmp	$0x30, %eax
	jne	1f
	mov	$0x20, %al
	out	%al, $0x20
	ret
1:	mov	$APIC, %eax
	movl	$0, 0xb0(%rax)
	ret

five:	# five interrupts, waited for halted: the time from the first to the fifth
	movl	$0, count(%rip)
	sti
1:	hlt
	cmpl	$1, count(%rip)
	jb	1b
	tsc	%r12
2:	hlt
	cmpl	$5, count(%rip)
	jb	2b
	cli
	tsc	%rdi
	sub	%r12, %rdi
	call	thousands
last:	mov	seen(%rip), %rdi
	call	hex
	jmp	nl
thousands:
	mov	%rdi, %rax
	xor	%edx, %edx
	mov	$1000, %ecx
	div	%rcx
	mov	%rax, %rdi
	jmp	hex

	.section .rodata
t_pit:	.asciz "8254"
t_once:	.asciz "once"
t_period: .asciz "periodic"
t_deadline: .asciz "deadline"
t_shadow: .asciz "sti"
t_clock: .asciz "clock"
	.bss
	.p2align 6
clock:	.skip	64
count:	.skip	4
