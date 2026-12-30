# Ring 3 (doc/asm/KERNEL-EMU-SURVEY.md, KE6's first part): a program entered by iretq and by sysretq, its system calls, what it may not do,
# its exceptions on the task's stack. The program runs in the loader's pages, opened to the user but for one.
# with: lib/pc.s
# stdout: "iretq 0000000000000010 000000000000000d 0000000000000018\n"
# stdout: "ring 3 0000000000000033 000000000000002b 0000000000000202\n"
# stdout: "syscall 0000000000000046 0000000000000010 0000000000000018 0000000000000401\n"
# stdout: "hlt from 0000000000000033 0000000000000048 000000000000002b 000000000000000d 0000000000000000\n"
# stdout: "cr3 from 0000000000000033 0000000000000048 000000000000002b 000000000000000d 0000000000000000\n"
# stdout: "rdmsr from 0000000000000033 0000000000000048 000000000000002b 000000000000000d 0000000000000000\n"
# stdout: "swapgs from 0000000000000033 0000000000000048 000000000000002b 000000000000000d 0000000000000000\n"
# stdout: "int 0x21 from 0000000000000033 0000000000000048 000000000000002b 000000000000000d 000000000000010a\n"
# stdout: "int3 from 0000000000000033 0000000000000048 000000000000002b 0000000000000003 0000000000000000\n"
# stdout: "read from 0000000000000033 0000000000000048 000000000000002b 000000000000000e 0000000000000005 0000000000007000\n"
# stdout: "write from 0000000000000033 0000000000000048 000000000000002b 000000000000000e 0000000000000007 0000000000007000\n"
# stdout: "jump from 0000000000000033 0000000000000048 000000000000002b 000000000000000e 0000000000000005 0000000000007000\n"
# stdout: "segment from 0000000000000033 0000000000000048 000000000000002b 000000000000000d 0000000000000018\n"
# stdout: "divide from 0000000000000033 0000000000000048 000000000000002b 0000000000000000 0000000000000000\n"
# stdout: "port 000000000000005a\n"
# stdout: "port 0x3fe from 0000000000000033 0000000000000048 000000000000002b 000000000000000d 0000000000000000\n"
# stdout: "ports 0x3fe, 0x3ff from 0000000000000033 0000000000000048 000000000000002b 000000000000000d 0000000000000000\n"
# stdout: "ldt 0000000000001234 00000000000000f3\n"
# stdout: "ldt, beyond from 0000000000000033 0000000000000048 000000000000002b 000000000000000d 000000000000000c\n"
# stdout: "end\n"
	.globl	_start
	.text
_start:
	call	pc_init
	lea	1f(%rip), %rax			# a return to ring 3 with the kernel's stack segment: refused, still in ring 0
	mov	%rax, resume(%rip)
	mov	%rsp, %rcx
	pushq	$0x18
	push	%rcx
	pushq	$2
	pushq	$0x33
	push	%rax
	lea	u_iret(%rip), %rdi
	call	say
	iretq
1:	mov	%rcx, %rsp
	mov	%cs, %edi
	call	hex
	call	note
	mov	%cr3, %rax			# the tables' entries on the way to the image: the user's too
	orq	$4, (%rax)
	mov	(%rax), %rbx
	and	$~0xfff, %rbx
	orq	$4, (%rbx)
	mov	(%rbx), %rbx
	and	$~0xfff, %rbx
	orq	$4, 8(%rbx)			# the 2 MiB at 0x200000; those at 0 stay the supervisor's
	mov	%cr3, %rax
	mov	%rax, %cr3
	mov	$0xc0000080, %ecx
	rdmsr
	or	$1, %eax			# syscall on
	wrmsr
	mov	$0xc0000081, %ecx
	xor	%eax, %eax
	mov	$0x00230010, %edx		# sysretq: SS 0x2b (AMD's keeps the 3 of this register), CS 0x33
	wrmsr
	mov	$0xc0000082, %ecx
	lea	entry(%rip), %rax
	xor	%edx, %edx
	wrmsr
	mov	$0xc0000084, %ecx
	mov	$0x601, %eax			# CF, IF and DF cleared at the entry
	xor	%edx, %edx
	wrmsr
	mov	$0xc0000102, %ecx
	lea	percpu(%rip), %rax
	xor	%edx, %edx
	wrmsr
	lea	kstack_top(%rip), %rax
	mov	%rax, percpu(%rip)
	lea	u_from(%rip), %rax
	mov	%rax, hook(%rip)
	movb	$0xee, idt+3*16+5(%rip)		# int3 is the program's to use, no other
	# ports 0x3f9 and 0x3ff are the program's: the bitmap within the task's segment, which is loaded again
	andb	$~2, tss+104+0x7f(%rip)
	andb	$~0x80, tss+104+0x7f(%rip)
	movw	$104+129-1, gdt_tss(%rip)
	movb	$0x89, gdt_tss+5(%rip)
	mov	$0x40, %eax
	ltr	%ax
	lea	ldt(%rip), %rax			# an LDT with a data segment of its own: at `word`, not used before
	lea	gdt_ldt(%rip), %rdi
	movw	$7, (%rdi)
	mov	%ax, 2(%rdi)
	shr	$16, %rax
	mov	%al, 4(%rdi)
	movb	$0x82, 5(%rdi)
	mov	%ah, 7(%rdi)
	lea	word(%rip), %rax
	movw	$7, ldt(%rip)
	mov	%ax, ldt+2(%rip)
	shr	$16, %rax
	mov	%al, ldt+4(%rip)
	movb	$0xf2, ldt+5(%rip)
	mov	%ah, ldt+7(%rip)
	mov	$0x60, %eax
	lldt	%ax
	pushq	$0x2b
	lea	ustack_top(%rip), %rax
	push	%rax
	pushq	$0x203				# IOPL 0: a port is the bitmap's to give
	pushq	$0x33
	lea	program(%rip), %rax
	push	%rax
	iretq

u_from:	# every exception: the ring it came from, and how far below the task's stack the frame is
	push	%rdi
	lea	u_exc(%rip), %rdi
	call	say
	mov	seen+24(%rip), %rdi
	call	hex
	lea	trap_top(%rip), %rdi
	sub	seen+56(%rip), %rdi
	call	hex
	mov	seen+48(%rip), %rdi
	call	hex
	pop	%rdi
	ret

entry:	# rax 0: say rdi; 1: hex rdi; 2: a line's end; 3: note; 4: finish; 5: the entry's own flags and stack
	swapgs
	mov	%rsp, %gs:8
	mov	%gs:0, %rsp
	push	%rcx
	push	%r11
	cmp	$1, %eax
	jb	0f
	je	1f
	cmp	$3, %eax
	jb	2f
	je	3f
	cmp	$5, %eax
	jb	finish
	pushfq
	pop	%rdi
	call	hex
	mov	%cs, %edi
	call	hex
	mov	%ss, %edi
	call	hex
	jmp	9f
0:	call	say
	jmp	9f
1:	call	hex
	jmp	9f
2:	call	nl
	jmp	9f
3:	call	note
9:	pop	%r11
	pop	%rcx
	mov	%gs:8, %rsp
	swapgs
	sysretq

	.macro	sys n
	mov	$\n, %eax
	syscall
	.endm
	.macro	utry text, at
	lea	\at(%rip), %rax
	mov	%rax, resume(%rip)
	lea	\text(%rip), %rdi
	sys	0
	.endm
program:
	lea	u_in(%rip), %rdi
	sys	0
	mov	%cs, %edi
	sys	1
	mov	%ss, %edi
	sys	1
	pushfq
	pop	%rdi
	and	$~0x8d5, %rdi			# but the arithmetic flags
	sys	1
	sys	2
	lea	u_entry(%rip), %rdi
	sys	0
	stc
	std
	sys	5
	pushfq
	pop	%rdi
	cld
	and	$0x401, %edi			# and sysretq gives them back
	sys	1
	mov	%rcx, %rdi
	lea	1f(%rip), %rax
	sub	%rax, %rdi
1:	sys	2
	utry	u_hlt, 1f
	hlt
1:	sys	3
	utry	u_cr, 1f
	mov	%cr3, %rax
1:	sys	3
	utry	u_msr, 1f
	mov	$0xc0000101, %ecx
	rdmsr
1:	sys	3
	utry	u_swapgs, 1f
	swapgs
1:	sys	3
	utry	u_int, 1f			# a gate that is not the program's
	int	$0x21
1:	sys	3
	utry	u_int3, 1f
	int3
1:	sys	3
	utry	u_read, 1f			# the supervisor's page
	mov	0x7000, %al
1:	sys	3
	utry	u_write, 1f
	movb	$1, 0x7000
1:	sys	3
	utry	u_jump, 1f
	mov	$0x7000, %eax
	jmp	*%rax
1:	sys	3
	utry	u_seg, 1f			# the kernel's data segment
	mov	$0x18, %eax
	mov	%eax, %ds
1:	sys	3
	utry	u_div, 1f
	xor	%ecx, %ecx
	div	%ecx
1:	sys	3
	lea	u_port(%rip), %rdi
	sys	0
	mov	$0x3ff, %edx
	mov	$0x5a, %al
	out	%al, %dx
	xor	%eax, %eax
	in	%dx, %al
	mov	%eax, %edi
	sys	1
	sys	2
	utry	u_port1, 1f			# the port before it
	mov	$0x3fe, %edx
	in	%dx, %al
1:	sys	3
	utry	u_port2, 1f			# and both at once
	mov	$0x3fe, %edx
	in	%dx, %ax
1:	sys	3
	lea	u_ldt(%rip), %rdi
	sys	0
	mov	$7, %eax
	mov	%eax, %fs
	mov	%fs:0, %rdi
	sys	1
	movzbl	ldt+5(%rip), %edi		# used now
	sys	1
	sys	2
	utry	u_ldt2, 1f			# the entry after the last
	mov	$15, %eax
	mov	%eax, %fs
1:	sys	3
	sys	4

	.data
	.p2align 3
ldt:	.quad	0
word:	.quad	0x1234
	.section .rodata
u_exc:	.asciz " from"
u_iret:	.asciz "iretq"
u_in:	.asciz "ring 3"
u_entry: .asciz "syscall"
u_hlt:	.asciz "hlt"
u_cr:	.asciz "cr3"
u_msr:	.asciz "rdmsr"
u_swapgs: .asciz "swapgs"
u_int:	.asciz "int 0x21"
u_int3:	.asciz "int3"
u_read:	.asciz "read"
u_write: .asciz "write"
u_jump:	.asciz "jump"
u_seg:	.asciz "segment"
u_port:	.asciz "port"
u_port1: .asciz "port 0x3fe"
u_port2: .asciz "ports 0x3fe, 0x3ff"
u_ldt:	.asciz "ldt"
u_ldt2:	.asciz "ldt, beyond"
u_div:	.asciz "divide"
	.bss
	.p2align 4
percpu:	.skip	16
	.skip	4096
ustack_top:
	.skip	4096
kstack_top:
