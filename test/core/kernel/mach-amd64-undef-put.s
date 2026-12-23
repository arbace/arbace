# amd64 on the flat dialect (doc/core/SPEC.md §46.8): what is written into a register's low 8 bits leaves the undefined bits above them. Refused.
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
	movb $1,%r11b
	shrl $8,%r11d
	movl %r11d,%edi
	movzbl %dil, %edi
	movl $231, %eax
	syscall
	hlt
	.size _start,.-_start
