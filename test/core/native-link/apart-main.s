# Our own writing: a program with thread-locals of apart.s's names, and weak names that nobody defines, whose addresses are 0: it says what the library reads.
	.text
	.globl	main
	.type	main, @function
main:
	pushq	%rbx
	call	apart_read@PLT
	movl	%eax, %esi
	movl	$nobody, %edx
	leaq	nobody(%rip), %rcx
	movq	nobody@GOTPCREL(%rip), %r8
	movq	nobody_else@GOTPCREL(%rip), %r9
	addq	nobody_word(%rip), %r9
	leaq	line(%rip), %rdi
	xorl	%eax, %eax
	call	printf@PLT
	xorl	%eax, %eax
	popq	%rbx
	ret
	.size	main, .-main
	.weak	nobody, nobody_else
	.section .rodata, "a", @progbits
line:	.asciz	"the library reads %d; nobody is at %d %ld %ld %ld\n"
	.data
	.balign	8
nobody_word: .quad nobody_else
	.section .tdata, "awT", @progbits
	.balign	4
	.globl	apart, apart_too
	.type	apart, @object
	.size	apart, 4
	.type	apart_too, @object
	.size	apart_too, 4
apart:	.long	40
apart_too: .long 50
	.section .note.GNU-stack, "", @progbits
