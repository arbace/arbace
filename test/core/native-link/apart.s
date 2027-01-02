# Our own writing: a library with a thread-local, which its function reads as the loader tells it to: a program's own thread-local of that name goes before the library's.
	.text
	.globl	apart_read
	.type	apart_read, @function
apart_read:
	pushq	%rbx
	.byte	0x66
	leaq	apart@tlsgd(%rip), %rdi
	.value	0x6666
	rex64
	call	__tls_get_addr@PLT
	movl	(%rax), %ebx
	movq	apart_too@gottpoff(%rip), %rax
	imull	$100, %fs:(%rax), %eax
	addl	%ebx, %eax
	popq	%rbx
	ret
	.size	apart_read, .-apart_read
	.section .tdata, "awT", @progbits
	.balign	4
	.globl	apart, apart_too
	.type	apart, @object
	.size	apart, 4
	.type	apart_too, @object
	.size	apart_too, 4
apart:	.long	4
apart_too: .long 5
	.section .note.GNU-stack, "", @progbits
