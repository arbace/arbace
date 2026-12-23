# amd64 on the flat dialect (doc/core/SPEC.md §46.9): readv brings five bytes for two places of four, over bytes with no value: the first place and one byte of the second have
# one then, and the next byte, which Linux does not write, traps where it is read. The processor ends with 0.
# exit: 0
	.text
	.globl _start
_start:	subq $128, %rsp
	leaq 64(%rsp), %rdi
	movl $22, %eax
	syscall
	movl 68(%rsp), %edi
	leaq txt(%rip), %rsi
	movl $5, %edx
	movl $1, %eax
	syscall
	fnstenv (%rsp)
	leaq 12(%rsp), %rax
	movq %rax, 80(%rsp)
	movq $4, 88(%rsp)
	leaq 20(%rsp), %rax
	movq %rax, 96(%rsp)
	movq $4, 104(%rsp)
	movl 64(%rsp), %edi
	leaq 80(%rsp), %rsi
	movl $2, %edx
	movl $19, %eax
	syscall
	cmpl $0x64636261, 12(%rsp)
	jne 1f
	cmpb $0x65, 20(%rsp)
	jne 1f
	movb 21(%rsp), %al
	xorl %edi, %edi
	jmp 2f
1:	movl $1, %edi
2:	movl $60, %eax
	syscall
	.data
txt:	.ascii "abcde"
