# amd64 on the flat dialect (doc/core/SPEC.md §46.8): a signal's handler stores rbx as it finds it, which has no defined value where the program sends the
# signal: refused at the system call, as a call of the handler there would be. The processor exits with r11's low byte.
	.text
	.globl _start
	.type _start,@function
_start:
	leaq act(%rip),%rsi
	leaq handler(%rip),%rax
	movq %rax,(%rsi)
	movq $0x4000004,8(%rsi)
	leaq restorer(%rip),%rax
	movq %rax,16(%rsi)
	movq $0,24(%rsi)
	movq $10,%rdi
	xorl %edx,%edx
	movq $8,%r10
	xorl %r8d,%r8d
	xorl %r9d,%r9d
	movq $13,%rax
	syscall
	movq $39,%rax
	syscall
	movq %rax,%rdi
	movq %r11,%rbx
	movq $10,%rsi
	movq $62,%rax
	syscall
	movq seen(%rip),%r12
	movzbl %r12b,%edi
	xorl %edx,%edx
	xorl %r10d,%r10d
	xorl %r8d,%r8d
	xorl %r9d,%r9d
	xorl %esi,%esi
	movl $231,%eax
	syscall
	hlt
	.size _start,.-_start
	.type handler,@function
handler:
	movq %rbx,seen(%rip)
	ret
	.size handler,.-handler
	.type w,@function
w:
	movq %rbx,seen(%rip)
	ret
	.size w,.-w
	.type send,@function
send:
	movq $10,%rsi
	movq $62,%rax
	syscall
	ret
	.size send,.-send
	.type restorer,@function
restorer:
	movq $15,%rax
	syscall
	hlt
	.size restorer,.-restorer
	.data
	.p2align 3
act:	.zero 32
seen:	.zero 8
