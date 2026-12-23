# amd64 on the flat dialect (doc/core/SPEC.md §46.8): g keeps what its caller left in r11 (bsf of 0), and needs it: the caller's has no defined value since the system call. The trap, by name.
	.text
	.globl _start
	.type _start,@function
_start:
	xorl %edi,%edi
	xorl %esi,%esi
	xorl %edx,%edx
	xorl %r10d,%r10d
	xorl %r8d,%r8d
	xorl %r9d,%r9d
	movl $39,%eax
	syscall
	movl za(%rip),%ebx
	call g
	movzbl %cl,%edi
	movl $231,%eax
	xorl %esi,%esi
	xorl %edx,%edx
	xorl %r10d,%r10d
	xorl %r8d,%r8d
	xorl %r9d,%r9d
	syscall
	hlt
	.size _start,.-_start
	.globl g
	.type g,@function
g:
	bsfq %rbx,%r11
	movq %r11,m(%rip)
	movq m(%rip),%rcx
	ret
	.size g,.-g
	.data
	.p2align 4
m:	.quad 0,0
za:	.long 0
