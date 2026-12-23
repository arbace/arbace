# amd64 on the flat dialect (doc/core/SPEC.md §46.8): a carry goes up alone: of add with an undefined bit 1, bits 1 and up have no value, bit 8 among them. Refused.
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
	andl $2,%r11d
	addl $254,%r11d
	shrl $8,%r11d
	movl %r11d,%edi
	movzbl %dil, %edi
	movl $231, %eax
	syscall
	hlt
	.size _start,.-_start
