# amd64 on the flat dialect (doc/core/SPEC.md §46.8): a shift by a count of no defined value gives none. Refused.
	.text
	.globl _start
	.type _start,@function
_start:	movl $39, %eax
	xorl %edi, %edi
	xorl %esi, %esi
	xorl %edx, %edx
	xorl %r10d, %r10d
	xorl %r8d, %r8d
	xorl %r9d, %r9d
	syscall
	movq %r11,%rcx
	movl $1,%edi
	shll %cl,%edi
	movzbl %dil, %edi
	movl $231, %eax
	syscall
	hlt
	.size _start,.-_start
