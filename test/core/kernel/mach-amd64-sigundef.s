# amd64 on the flat dialect (doc/core/SPEC.md §46.8): registers with no defined value (rbx and xmm3, copies of r11 since a system call) are in the frame of a
# signal's handler, and nothing needs them: they are written there as they are, and the program runs.
# exit: 5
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
	movq %r11,%xmm3
	movq $10,%rsi
	movq $62,%rax
	syscall
	movl $5,%r12d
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
