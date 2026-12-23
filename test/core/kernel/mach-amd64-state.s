# amd64's judge of single functions on the flat dialect (doc/core/SPEC.md §46.6): every function of `functions` is called with every register
# seeded, and the 16 general registers and the 16 vector registers as it leaves them and the memory at `area` are written to stdout, 640 bytes a
# function. The stack and the area are the program's own, so that every address is the same wherever it runs. The processor's output is
# mach-amd64-state.txt.
# exit: 0
# judge: cpu
# with: mach-amd64-musl.s
	.text
	.globl	_start
_start:
	leaq	stack_top(%rip), %rsp
	leaq	functions(%rip), %rbx
	movq	%rbx, next(%rip)
1:	movq	next(%rip), %rbx
	movq	(%rbx), %rax
	testq	%rax, %rax
	je	9f
	addq	$8, %rbx
	movq	%rbx, next(%rip)
	movq	%rax, target(%rip)
	# the area: 32 words of a small sequence
	leaq	area(%rip), %rdi
	movl	$32, %ecx
	movabsq	$0x9e3779b97f4a7c15, %rdx
	movq	%rdx, %rax
2:	movq	%rax, (%rdi)
	addq	%rdx, %rax
	xorq	$0x55, %rax
	addq	$8, %rdi
	decq	%rcx
	jne	2b
	# the registers: rdi the area, rsi 5, the others seeds
	.irp	r, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15
	movups	(area + 8 * \r)(%rip), %xmm\r
	.endr
	leaq	area(%rip), %rdi
	movl	$5, %esi
	movq	$-3, %rdx
	movabsq	$0x123456789abcdef0, %rcx
	movl	$0x80000000, %r8d
	movl	$77, %r9d
	movq	$-1, %r10
	movabsq	$0x7fffffffffffffff, %r11
	movl	$0x1000, %ebx
	movl	$0x1001, %ebp
	movl	$0x1002, %r12d
	movl	$0x1003, %r13d
	movl	$0x1004, %r14d
	movl	$0x1005, %r15d
	movl	$0x2000, %eax
	subq	$384, %rsp
	callq	*target(%rip)
	movq	%rax, (%rsp)
	movq	%rbx, 8(%rsp)
	movq	%rcx, 16(%rsp)
	movq	%rdx, 24(%rsp)
	movq	%rsi, 32(%rsp)
	movq	%rdi, 40(%rsp)
	movq	%rbp, 48(%rsp)
	movq	%rsp, 56(%rsp)
	.irp	r, 8, 9, 10, 11, 12, 13, 14, 15
	movq	%r\r, (8 * \r)(%rsp)
	.endr
	.irp	r, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15
	movups	%xmm\r, (128 + 16 * \r)(%rsp)
	.endr
	movl	$1, %edi
	movq	%rsp, %rsi
	movl	$384, %edx
	movl	$1, %eax
	syscall
	movl	$1, %edi
	leaq	area(%rip), %rsi
	movl	$256, %edx
	movl	$1, %eax
	syscall
	addq	$384, %rsp
	jmp	1b
9:	xorl	%edi, %edi
	movl	$231, %eax
	syscall

# musl's strlen, from an address that is no multiple of 8 and from one that is
strlens:
	movb	$0, 61(%rdi)
	pushq	%rdi
	addq	$3, %rdi
	callq	strlen
	popq	%rdi
	movq	%rax, 128(%rdi)
	pushq	%rdi
	addq	$56, %rdi
	callq	strlen
	popq	%rdi
	movq	%rax, 136(%rdi)
	retq

# musl's memcpy: the destination aligned as the source is, and each of the other three ways
copies:
	pushq	%rbx
	movq	%rdi, %rbx
	leaq	5(%rbx), %rdi
	leaq	133(%rbx), %rsi
	movl	$77, %edx
	callq	memcpy
	leaq	96(%rbx), %rdi
	leaq	1(%rbx), %rsi
	movl	$50, %edx
	callq	memcpy
	leaq	161(%rbx), %rdi
	leaq	3(%rbx), %rsi
	movl	$39, %edx
	callq	memcpy
	leaq	203(%rbx), %rdi
	leaq	4(%rbx), %rsi
	movl	$45, %edx
	callq	memcpy
	popq	%rbx
	retq

# musl's memset: short, by eights, and by the string instruction
fills:	pushq	%rbx
	movq	%rdi, %rbx
	leaq	1(%rbx), %rdi
	movl	$0x5a, %esi
	movl	$6, %edx
	callq	memset
	leaq	9(%rbx), %rdi
	movl	$0xa5, %esi
	movl	$101, %edx
	callq	memset
	leaq	113(%rbx), %rdi
	movl	$0x33, %esi
	movl	$140, %edx
	callq	memset
	popq	%rbx
	retq

# musl's atoi over three texts
numbers:
	pushq	%rbx
	movq	%rdi, %rbx
	leaq	text1(%rip), %rdi
	callq	atoi
	movslq	%eax, %rcx
	movq	%rcx, (%rbx)
	leaq	text2(%rip), %rdi
	callq	atoi
	movslq	%eax, %rcx
	movq	%rcx, 8(%rbx)
	leaq	text3(%rip), %rdi
	callq	atoi
	movslq	%eax, %rcx
	movq	%rcx, 16(%rbx)
	popq	%rbx
	retq

# musl's qsort: the 32 words as signed numbers, then 25 of them by their low 16 bits, 10 bytes an element
sorts:	pushq	%rbx
	movq	%rdi, %rbx
	movl	$32, %esi
	movl	$8, %edx
	leaq	compare(%rip), %rcx
	callq	qsort
	movq	%rbx, %rdi
	movl	$25, %esi
	movl	$10, %edx
	leaq	compare16(%rip), %rcx
	callq	qsort
	popq	%rbx
	retq
compare:
	movq	(%rdi), %rcx
	xorl	%eax, %eax
	cmpq	(%rsi), %rcx
	setg	%al
	movl	$-1, %ecx
	cmovll	%ecx, %eax
	retq
compare16:
	movzwl	(%rdi), %eax
	movzwl	(%rsi), %ecx
	subl	%ecx, %eax
	retq

# a number in decimal and in hexadecimal, as a printf writes them
prints:	pushq	%rbx
	movq	%rdi, %rbx
	leaq	64(%rbx), %rsi
	movq	(%rbx), %rdi
	callq	decimal
	leaq	96(%rbx), %rsi
	movq	$-90210, %rdi
	callq	decimal
	leaq	128(%rbx), %rsi
	movq	8(%rbx), %rdi
	callq	hexadecimal
	popq	%rbx
	retq
# rdi in decimal, its last digit before rsi; the first byte in rax
	.globl	decimal
decimal:
	movq	%rdi, %rcx
	movq	%rdi, %r8
	negq	%rcx
	cmovsq	%rdi, %rcx
	movabsq	$0xcccccccccccccccd, %r9
1:	movq	%rcx, %rax
	mulq	%r9
	shrq	$3, %rdx
	leaq	(%rdx,%rdx,4), %rax
	addq	%rax, %rax
	subq	%rax, %rcx
	addb	$48, %cl
	decq	%rsi
	movb	%cl, (%rsi)
	movq	%rdx, %rcx
	testq	%rdx, %rdx
	jne	1b
	testq	%r8, %r8
	jns	2f
	decq	%rsi
	movb	$45, (%rsi)
2:	movq	%rsi, %rax
	retq
hexadecimal:
	leaq	digits(%rip), %rcx
1:	movl	%edi, %eax
	andl	$15, %eax
	movb	(%rcx,%rax), %al
	decq	%rsi
	movb	%al, (%rsi)
	shrq	$4, %rdi
	jne	1b
	movq	%rsi, %rax
	retq

# parts of registers: what a write of 8, 16 and 32 bits leaves above it
parts:	notq	%rax
	movb	%dl, %al
	movb	%dh, %ah
	movw	%cx, %bx
	movl	%edx, %ebp
	movsbl	%ah, %esi
	movzwl	%cx, %r9d
	movswq	(%rdi), %r10
	bswapl	%r11d
	addb	%bh, %bl
	xchgb	%ah, %al
	shldq	$13, %rcx, %rdx
	rolw	$5, %r12w
	leal	-8(%r13,%r14,4), %r15d
	movzbl	%ch, %ecx
	retq

# carries, products and quotients of 128 bits
wide:	movq	(%rdi), %rax
	movq	8(%rdi), %rdx
	addq	16(%rdi), %rax
	adcq	24(%rdi), %rdx
	sbbq	%r12, %r12
	movq	%rax, 32(%rdi)
	movq	%rdx, 40(%rdi)
	mulq	48(%rdi)
	movq	%rax, %r13
	movq	%rdx, %r14
	movq	$-1000003, %rax
	cqto
	idivq	%rsi
	movq	%rdx, %r15
	imulq	$-77, 56(%rdi), %rbx
	seto	%bl
	rorq	$1, %rbp
	retq

# floats, and 128 bits at a time
floats:	cvtsi2sdq	%rsi, %xmm0
	cvtsi2sdl	%r9d, %xmm1
	movapd	%xmm1, %xmm2
	divsd	%xmm0, %xmm2
	sqrtsd	%xmm2, %xmm3
	mulsd	%xmm3, %xmm1
	cvttsd2si	%xmm1, %rax
	cvtsd2ss	%xmm3, %xmm4
	ucomisd	%xmm0, %xmm3
	seta	%bl
	setb	%bh
	pxor	%xmm5, %xmm6
	paddq	%xmm7, %xmm8
	pcmpeqd	%xmm9, %xmm9
	psubd	%xmm9, %xmm10
	movmskpd	%xmm11, %ecx
	punpckldq	%xmm12, %xmm13
	pshufd	$27, %xmm14, %xmm15
	movdqu	%xmm13, 40(%rdi)
	retq

# zeros and ones counted, of 0 too: a bsf or bsr of 0 leaves its register, as AMD's manual says (Intel's: undefined)
counts:	bsfq	(%rdi), %rax
	bsrl	%ecx, %ebx
	xorl	%edx, %edx
	bsfq	%rdx, %r8
	bsrq	%rdx, %r11
	tzcntw	%dx, %r9w
	lzcntl	%esi, %r12d
	lzcntw	%cx, %r13w
	tzcntq	%rcx, %r14
	popcntq	%rcx, %r15
	popcntl	%r10d, %ebp
	retq

# a loop's flags: the count kept while the carry of a sum of 256 bits goes from turn to turn
sum256:	movl	$4, %ecx
	xorl	%eax, %eax
1:	movq	(%rdi,%rax,8), %rdx
	adcq	32(%rdi,%rax,8), %rdx
	movq	%rdx, 64(%rdi,%rax,8)
	incq	%rax
	decq	%rcx
	jne	1b
	setc	%cl
	retq

	.section	.rodata
text1:	.asciz	" \t-12345678x"
text2:	.asciz	"+2147483647"
text3:	.asciz	"007"
digits:	.ascii	"0123456789abcdef"
	.data
	.p2align	3
functions:
	.quad	strlens, copies, fills, numbers, sorts, prints, parts, wide, floats, counts, sum256, 0
	.bss
	.p2align	4
next:	.skip	8
target:	.skip	8
area:	.skip	256
	.skip	8192
stack_top:
	.skip	16
