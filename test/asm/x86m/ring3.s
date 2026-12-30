# The time, refused to a program (CR4.TSD). Each line: the exception and its error code, 0xffff none. By the second reader (2026-12-28), whose other half,
# accesses that are not aligned (CR0.AM with the program's flag AC), the machine doesn't have.
# with: lib/pc.s
# stdout: "rdtsc, TSD 000000000000000d 0000000000000000\n"
# stdout: "rdtscp, TSD 000000000000000d 0000000000000000\n"
# stdout: "end\n"
	.globl	_start
	.text
	.macro	T text, insn:vararg
	.pushsection .rodata
8:	.asciz	"\text"
	.popsection
	lea	8b(%rip), %rdi
	call	say				# the ports are ring 3's: IOPL 3
	lea	9f(%rip), %rax
	mov	%rax, resume(%rip)
	\insn
9:	call	note
	.endm
_start:	call	pc_init
	mov	%cr3, %rax			# the image's 2 MiB the user's too, and those at 0
	orq	$4, (%rax)
	mov	(%rax), %rbx
	and	$~0xfff, %rbx
	orq	$4, (%rbx)
	mov	(%rbx), %rbx
	and	$~0xfff, %rbx
	orq	$4, 8(%rbx)
	mov	%cr3, %rax
	mov	%rax, %cr3
	mov	%cr4, %rax
	or	$0x604, %rax			# TSD
	mov	%rax, %cr4
	pushq	$0x2b
	lea	top(%rip), %rax
	push	%rax
	pushq	$0x3002
	pushq	$0x33
	lea	program(%rip), %rax
	push	%rax
	iretq
program:
	T "rdtsc, TSD", rdtsc
	T "rdtscp, TSD", rdtscp
	lea	finish(%rip), %rax
	mov	%rax, hook(%rip)
	ud2
	.bss
	.balign	16
	.skip	4096
top:
