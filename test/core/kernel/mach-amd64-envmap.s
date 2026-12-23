# amd64 on the flat dialect (doc/core/SPEC.md §46.9): a page where x87's environment left bytes with no value, mapped anew at the same address, first over
# itself and then after it was unmapped: its zeros have a value. The exit status 0, or the failing step's
# exit: 0
	.text
	.globl	_start
	.type	_start,@function
_start:	xorl	%edi, %edi
	movl	$0x22, %r10d
	call	map
	movq	%rax, %rbx
	fld1
	fnstenv	4000(%rbx)		# past the length asked for, in its page
	movl	$1, %ebp
	movq	%rbx, %rdi
	movl	$0x32, %r10d		# MAP_FIXED over it
	call	map
	cmpl	$0, 4012(%rbx)
	jne	out
	movl	$2, %ebp
	fnstenv	4000(%rbx)
	movq	%rbx, %rdi
	movl	$4096, %esi
	movl	$11, %eax
	syscall
	movq	%rbx, %rdi
	movl	$0x32, %r10d
	call	map
	cmpl	$0, 4012(%rbx)
	jne	out
	xorl	%ebp, %ebp
out:	movl	%ebp, %edi
	movl	$60, %eax
	syscall
	ud2
	.size	_start, .-_start
	.globl	map
	.type	map,@function
map:	movl	$100, %esi
	movl	$3, %edx
	movq	$-1, %r8
	xorl	%r9d, %r9d
	movl	$9, %eax
	syscall
	ret
	.size	map, .-map
