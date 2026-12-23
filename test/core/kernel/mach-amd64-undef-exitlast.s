# amd64 on the flat dialect (undef-any-1223, doc/core/SPEC.md §46.8): exit as its function's last instruction, r11 of no defined value since a
# system call, and another function, g, after it in the text that stores r11. exit does not come back (run.ae's `ends`): nothing falls into g,
# and a trap by name stands after the call should it come back. It runs.
# exit: 3
	.text
	.globl	_start
	.type	_start,@function
_start:	movl	$39, %eax
	syscall
	movl	$3, %edi
	movl	$60, %eax
	syscall
	.size	_start, .-_start
	.globl	g
	.type	g,@function
g:	movq	%r11, kept(%rip)
	ret
	.size	g, .-g
	.data
	.p2align 3
kept:	.quad	0
