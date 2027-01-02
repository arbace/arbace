# Our own writing: the start of a program that is loaded with the C library: main, and the lists of what runs before and after it, handed to the library's start.
	.text
	.globl	_start
	.type	_start, @function
_start:
	xorl	%ebp, %ebp
	movq	(%rsp), %rsi
	leaq	8(%rsp), %rdx
	leaq	main(%rip), %rdi
	leaq	before(%rip), %rcx
	leaq	after(%rip), %r8
	xorl	%r9d, %r9d
	andq	$-16, %rsp
	call	__libc_start_main@PLT
	hlt
	.size	_start, .-_start
	.section .init, "ax", @progbits
	.globl _init
before:
_init:	ret
	.section .fini, "ax", @progbits
	.globl _fini
after:
_fini:	ret
