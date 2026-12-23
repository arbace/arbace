# mach-amd64-undef-bits.c as gcc 15.2.0 compiles it, but for its .file, .ident and .note (doc/core/SPEC.md §46.8)
# exit: 9
# stdout: "0000000000000001\n0000000000000000\n09f918d5bfa57b65\n1bfa5e3ea9a0fa7a\n923198a6eab25a1c\n43da3dabab2c9b46\n8caf834447546fed\n9dd791033d78bae3\n517a2081184a96cf\n4260615cb2035622\ncd1b93841377c16a\nb96f274e8061d00a\n0d4f8d824268da99\n1ba222c6f54fdcbb\n36a23617b4a7e0bb\na7a48cdee0576c1b\neced0efdd5686edb\n19b4d0bc2857b0bb\n8ee546c81d5fec1b\nb3c3923b715fccbb\ne0aeb532ba986d7b\n1827f12498774edb\n1827f12498774edb\n"
	.text
#APP
	.text
	.globl	_start
_start:
	xorl	%ebp, %ebp
	andq	$-16, %rsp
	call	main
	movl	%eax, %edi
	movl	$60, %eax
	syscall

#NO_APP
	.section	.rodata.str1.1,"aMS",@progbits,1
.LC0:
	.string	"0123456789abcdef"
	.text
	.p2align 4
	.type	put, @function
put:
	leaq	-40(%rsp), %rsi
	movq	%rdi, %r8
	movl	$60, %ecx
	movq	%rsi, %rax
	leaq	-24(%rsp), %rdi
	.p2align 5
	.p2align 4
	.p2align 3
.L2:
	movq	%r8, %rdx
	addq	$1, %rax
	shrq	%cl, %rdx
	subl	$4, %ecx
	andl	$15, %edx
	movzbl	.LC0(%rdx), %edx
	movb	%dl, -1(%rax)
	cmpq	%rdi, %rax
	jne	.L2
	movb	$10, -24(%rsp)
	movl	$1, %edi
	movl	$17, %edx
#APP
# 11 "test/core/kernel/mach-amd64-undef-bits.c" 1
	movl	$1, %eax
	syscall
# 0 "" 2
#NO_APP
	ret
	.size	put, .-put
	.p2align 4
	.type	none, @function
none:
#APP
# 14 "test/core/kernel/mach-amd64-undef-bits.c" 1
	movl	$39, %eax
	syscall
# 0 "" 2
#NO_APP
	ret
	.size	none, .-none
	.p2align 4
	.type	above, @function
above:
#APP
# 19 "test/core/kernel/mach-amd64-undef-bits.c" 1
	bsrq	%rdi, %r11
	xorl	$63, %r11d
# 0 "" 2
#NO_APP
	movq	%r11, %rax
	ret
	.size	above, .-above
	.p2align 4
	.type	divide, @function
divide:
	pushq	%r13
	movq	%rdx, %r10
	pushq	%r12
	movq	%rdi, %r12
	pushq	%rbx
	movq	%r8, %rbx
	subq	$32, %rsp
	testq	%rcx, %rcx
	je	.L14
	cmpq	%rdx, %rdi
	movq	%rsi, %rdx
	movq	%rsi, %r13
	movl	$0, %r8d
	sbbq	%rcx, %rdx
	movl	$0, %r9d
	jnc	.L15
.L9:
	movq	%r12, (%rbx)
	movq	%r8, %rax
	movq	%r9, %rdx
	movq	%r13, 8(%rbx)
	addq	$32, %rsp
	popq	%rbx
	popq	%r12
	popq	%r13
	ret
	.p2align 4,,10
	.p2align 3
.L15:
	movq	%r10, (%rsp)
	movq	%rsi, 16(%rsp)
	movq	%rcx, 8(%rsp)
	movq	%rcx, 24(%rsp)
	call	none
	movq	24(%rsp), %rdi
	call	above
	movq	(%rsp), %r10
	movq	8(%rsp), %r11
	testq	%rax, %rax
	movq	16(%rsp), %rsi
	movq	%rax, %rdi
	je	.L16
	movl	%eax, %ecx
	xorl	%edx, %edx
	shldq	%cl, %r10, %r11
	salq	%cl, %r10
	testb	$64, %al
	cmovne	%r10, %r11
	cmovne	%rdx, %r10
	shldq	%cl, %r12, %r13
	xorl	%r8d, %r8d
	salq	%cl, %r12
	testb	$64, %al
	cmovne	%r12, %r13
	cmovne	%r8, %r12
	negl	%ecx
	xorl	%r9d, %r9d
	shrq	%cl, %rsi
	movq	%r13, %rax
	movq	%rsi, %rdx
#APP
# 36 "test/core/kernel/mach-amd64-undef-bits.c" 1
	divq	%r11
# 0 "" 2
#NO_APP
	movq	%rdx, %r13
	movq	%rax, %rcx
	movq	%rax, %r8
	mulq	%r10
	movq	%r13, %rsi
	cmpq	%rax, %r12
	sbbq	%rdx, %rsi
	jnc	.L11
	subq	%r10, %rax
	sbbq	%r11, %rdx
	subq	$1, %rcx
	xorl	%r9d, %r9d
	movq	%rcx, %r8
.L11:
	subq	%rax, %r12
	movl	%edi, %ecx
	sbbq	%rdx, %r13
	xorl	%eax, %eax
	shrdq	%cl, %r13, %r12
	shrq	%cl, %r13
	andl	$64, %ecx
	cmovne	%r13, %r12
	cmovne	%rax, %r13
	jmp	.L9
	.p2align 4,,10
	.p2align 3
.L14:
	movq	%rsi, %rax
	xorl	%edx, %edx
	xorl	%r13d, %r13d
	divq	%r10
	movq	%rax, %rsi
	movq	%rdi, %rax
	movq	%rsi, %r9
#APP
# 27 "test/core/kernel/mach-amd64-undef-bits.c" 1
	divq	%r10
# 0 "" 2
#NO_APP
	movq	%rdx, %r12
	movq	%rax, %r8
	jmp	.L9
	.p2align 4,,10
	.p2align 3
.L16:
	subq	%r10, %r12
	movl	$1, %r8d
	sbbq	%r11, %r13
	xorl	%r9d, %r9d
	jmp	.L9
	.size	divide, .-divide
	.p2align 4
	.type	divs, @function
divs:
	subq	$24, %rsp
	movq	%rdx, %r10
	movq	%rcx, %r11
	testq	%rcx, %rcx
	js	.L26
	movq	%rdi, %rax
	movq	%rsi, %rdx
	testq	%rsi, %rsi
	js	.L27
.L22:
	movq	%rdx, %rsi
	movq	%rsp, %r8
	movq	%rax, %rdi
	movq	%r10, %rdx
	movq	%r11, %rcx
	call	divide
	addq	$24, %rsp
	ret
	.p2align 4,,10
	.p2align 3
.L27:
	negq	%rax
	adcq	$0, %rdx
	negq	%rdx
.L25:
	movq	%rdx, %rsi
	movq	%rsp, %r8
	movq	%rax, %rdi
	movq	%r10, %rdx
	movq	%r11, %rcx
	call	divide
	negq	%rax
	adcq	$0, %rdx
	addq	$24, %rsp
	negq	%rdx
	ret
	.p2align 4,,10
	.p2align 3
.L26:
	negq	%r10
	movq	%rdi, %rax
	movq	%rsi, %rdx
	adcq	$0, %r11
	negq	%r11
	testq	%rsi, %rsi
	jns	.L25
	negq	%rax
	adcq	$0, %rdx
	negq	%rdx
	jmp	.L22
	.size	divs, .-divs
	.p2align 4
	.type	mods, @function
mods:
	movq	%rsi, %r8
	movq	%rdx, %rsi
	subq	$24, %rsp
	movq	%rcx, %rax
	negq	%rsi
	adcq	$0, %rcx
	negq	%rcx
	cmovs	%rdx, %rsi
	cmovs	%rax, %rcx
	movq	%r8, %rdx
	movq	%rdi, %rax
	testq	%r8, %r8
	js	.L32
	movq	%r8, %rax
	movq	%rsi, %rdx
	movq	%rsp, %r8
	movq	%rax, %rsi
	call	divide
	movq	(%rsp), %rax
	movq	8(%rsp), %rdx
	addq	$24, %rsp
	ret
	.p2align 4,,10
	.p2align 3
.L32:
	negq	%rax
	movq	%rsp, %r8
	adcq	$0, %rdx
	movq	%rax, %rdi
	negq	%rdx
	movq	%rdx, %rax
	movq	%rsi, %rdx
	movq	%rax, %rsi
	call	divide
	movq	(%rsp), %rax
	xorl	%edx, %edx
	negq	%rax
	sbbq	8(%rsp), %rdx
	addq	$24, %rsp
	ret
	.size	mods, .-mods
	.p2align 4
	.type	part, @function
part:
#APP
# 47 "test/core/kernel/mach-amd64-undef-bits.c" 1
	testq	%rdi, %rdi
	setne	%r11b
	orl	%esi, %r11d
	movzbl	%r11b, %r11d
# 0 "" 2
#NO_APP
	leaq	(%r11,%r11,2), %rax
	ret
	.size	part, .-part
	.p2align 4
	.type	shifts, @function
shifts:
#APP
# 53 "test/core/kernel/mach-amd64-undef-bits.c" 1
	movb	%dil, %r11b
	shlq	$56, %r11
# 0 "" 2
#NO_APP
	movq	%r11, %rax
#APP
# 55 "test/core/kernel/mach-amd64-undef-bits.c" 1
	movb	%dil, %r11b
	shll	$24, %r11d
	sarl	$24, %r11d
# 0 "" 2
#NO_APP
	xorq	%r11, %rax
	ret
	.size	shifts, .-shifts
	.p2align 4
	.type	cuts, @function
cuts:
#APP
# 61 "test/core/kernel/mach-amd64-undef-bits.c" 1
	movb	%dil, %r11b
	andl	$0x7f, %r11d
# 0 "" 2
#NO_APP
	leaq	(%r11,%r11,4), %rdx
#APP
# 63 "test/core/kernel/mach-amd64-undef-bits.c" 1
	movw	%di, %r11w
	addl	$77, %r11d
	movswq	%r11w, %r11
# 0 "" 2
#NO_APP
	addq	%r11, %rdx
	leaq	0(,%rdx,8), %rax
	subq	%rdx, %rax
#APP
# 65 "test/core/kernel/mach-amd64-undef-bits.c" 1
	movw	%di, %r11w
	orq	$-65536, %r11
# 0 "" 2
#NO_APP
	xorq	%r11, %rax
	ret
	.size	cuts, .-cuts
	.section	.text.startup,"ax",@progbits
	.p2align 4
	.globl	main
	.type	main, @function
main:
	pushq	%r15
	pushq	%r14
	pushq	%r13
	pushq	%r12
	movl	$vs.0, %r12d
	pushq	%rbp
	movl	$1, %ebp
	pushq	%rbx
	subq	$40, %rsp
	movl	$0, 28(%rsp)
	.p2align 4
	.p2align 3
.L37:
	movl	28(%rsp), %r13d
	movl	$2863311531, %eax
	movl	$vs.0, %r15d
	movq	%r13, %rcx
	imulq	%rax, %r13
	shrq	$33, %r13
	leal	0(%r13,%r13,2), %eax
	subl	%eax, %ecx
	movl	%ecx, 24(%rsp)
	jmp	.L39
	.p2align 4,,10
	.p2align 3
.L38:
	movq	(%r15), %r13
	movq	8(%r15), %r14
	addq	$16, %r15
	movq	(%r12), %rdi
	movq	8(%r12), %rsi
	movq	%r14, %rcx
	movq	%r13, %rdx
	movq	%rdi, 16(%rsp)
	movq	%rsi, 8(%rsp)
	call	divs
	movq	16(%rsp), %rdi
	movq	8(%rsp), %rsi
	movq	%r14, %rcx
	movq	%rdx, (%rsp)
	movq	%r13, %rdx
	movq	%rax, %rbx
	call	mods
	xorq	%rbp, %rbx
	movq	%rdx, %rcx
	leaq	(%rax,%rax,2), %rax
	addq	(%rsp), %rax
	movabsq	$1099511628211, %rdx
	imulq	%rbx, %rdx
	leaq	(%rax,%rcx), %rbx
	xorq	%rdx, %rbx
	movq	%rbx, %rbp
	shrq	$29, %rbp
	xorq	%rbx, %rbp
	cmpq	$vs.0+96, %r15
	je	.L45
.L39:
	movl	24(%rsp), %eax
	testl	%eax, %eax
	jne	.L38
	movq	%rbp, %rdi
	call	put
	jmp	.L38
	.p2align 4,,10
	.p2align 3
.L45:
	addl	$1, 28(%rsp)
	addq	$16, %r12
	cmpl	$6, 28(%rsp)
	jne	.L37
	movq	%rbp, %rdi
	xorl	%r13d, %r13d
	xorl	%r12d, %r12d
	call	put
	.p2align 4
	.p2align 3
.L41:
	call	none
	movq	%rbp, %rbx
	movq	%r12, %rdi
	movq	%r13, %rsi
	andl	$3, %edi
	salq	$5, %rbx
	addq	$1, %r12
	addq	$1000003, %r13
	call	part
	subq	%rbp, %rbx
	addq	%rax, %rbx
	call	none
	movq	%rbx, %rdi
	call	shifts
	xorq	%rax, %rbx
	call	none
	movq	%rbx, %rdi
	shrq	$3, %rdi
	call	cuts
	leaq	(%rbx,%rax), %rbp
	movq	%rbp, %rdi
	call	put
	cmpq	$9, %r12
	jne	.L41
	movq	%rbp, %rdi
	call	put
	addq	$40, %rsp
	movl	$9, %eax
	popq	%rbx
	popq	%rbp
	popq	%r12
	popq	%r13
	popq	%r14
	popq	%r15
	ret
	.size	main, .-main
	.section	.rodata
	.align 32
	.type	vs.0, @object
	.size	vs.0, 96
vs.0:
	.quad	-81985529216486896
	.quad	81985529216486895
	.quad	-5
	.quad	-4929
	.quad	9
	.quad	3
	.quad	-12345678901234567
	.quad	-1
	.quad	7
	.quad	0
	.quad	0
	.quad	4611686018427387904
