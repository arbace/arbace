# x86i's hand-written program (dropped-words-2-1224): a lock prefix met in raw bytes before a lockable instruction whose
# destination is memory runs it (fault-lock-mov.s's control): incl, xaddl and cmpxchgl on a stack word, 0 + 1 + 5 = 6.
# exit: 6
	.globl	_start
	.text
_start:
	leaq	-8(%rsp), %rdi
	movl	$0, (%rdi)
	.byte	0xf0
	incl	(%rdi)
	movl	$5, %eax
	.byte	0xf0
	xaddl	%eax, (%rdi)
	movl	$7, %eax
	movl	$9, %ecx
	.byte	0xf0
	cmpxchgl %ecx, (%rdi)
	movl	(%rdi), %edi
	movl	$60, %eax
	syscall
