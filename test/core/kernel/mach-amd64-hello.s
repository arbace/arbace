# A static program for amd64 on the flat dialect (doc/core/SPEC.md §46.6): it sorts eight numbers with musl's qsort, writes each in decimal, and
# leaves with musl's strlen of its text as the status, and what rcx is off after a system call.
# exit: 15
# stdout: "-1000000\n-77\n-1\n0\n9\n42\n65536\n123456789012\nsorted by qsort"
# judge: cpu
# with: mach-amd64-musl.s
	.text
	.globl	_start
_start:
	xorl	%ebp, %ebp
	andq	$-16, %rsp
	leaq	values(%rip), %rdi
	movl	$8, %esi
	movl	$8, %edx
	leaq	compare(%rip), %rcx
	callq	qsort
	xorl	%ebx, %ebx
1:	leaq	values(%rip), %rax
	movq	(%rax,%rbx,8), %rdi
	leaq	line_end(%rip), %rsi
	callq	decimal
	leaq	line_end+1(%rip), %rdx
	movq	%rax, %rsi
	subq	%rax, %rdx
	movl	$1, %edi
	movl	$1, %eax
	syscall
	incl	%ebx
	cmpl	$8, %ebx
	jb	1b
	leaq	text(%rip), %rdi
	callq	strlen
	movq	%rax, %r12
	movl	$1, %edi
	leaq	text(%rip), %rsi
	movq	%rax, %rdx
	movl	$1, %eax
	syscall
	# the call leaves the address after it in rcx
after:	leaq	after(%rip), %rax
	subq	%rax, %rcx
	leal	(%r12,%rcx), %edi
	movl	$231, %eax
	syscall
	hlt
compare:
	movq	(%rdi), %rcx
	xorl	%eax, %eax
	cmpq	(%rsi), %rcx
	setg	%al
	movl	$-1, %ecx
	cmovll	%ecx, %eax
	retq
decimal:
	movq	%rdi, %rax
	movq	%rdi, %r8
	negq	%rax
	cmovsq	%rdi, %rax
	movl	$10, %ecx
1:	xorl	%edx, %edx
	divq	%rcx
	addb	$48, %dl
	decq	%rsi
	movb	%dl, (%rsi)
	testq	%rax, %rax
	jne	1b
	testq	%r8, %r8
	jns	2f
	decq	%rsi
	movb	$45, (%rsi)
2:	movq	%rsi, %rax
	retq
	.section	.rodata
text:	.asciz	"sorted by qsort"
	.data
	.p2align	3
values:	.quad	42, -77, 123456789012, 0, -1, 65536, -1000000, 9
line:	.skip	24
line_end:
	.byte	10
