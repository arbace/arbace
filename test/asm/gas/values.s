# (kasm-1226) which encoding is chosen: immediates by value and by symbol, the accumulator's, VEX sources, registers behind symbols
.text
	add $1, %rax
	add $128, %rax
	add $-128, %eax
	add $x, %rax
	add $x, %rbx
	add $x, %ebx
	add $x, %bx
	add $x, %bl
	cmp $x, %al
	cmpl $x, (%rax)
	cmpq $x, 8(%rax)
	cmpb $x, 8(%rax)
	imul $x, %rax, %rbx
	imul $5, %rax, %rbx
	push $x
	push $5
	push $300
	pushw $5
	mov $5, %rax
	mov $-5, %rax
	mov $0xffffffff, %rax
	mov $0x100000000, %rax
	movq $0x7fffffff, %rbx
	movabs $5, %rax
	mov $x, %rcx
	mov $later-early, %eax
	add $later-early, %rax
	add $1f-0f, %rbx
0:	ret
1:	mov x(%rax), %ebx
	mov x-0b(%rax), %ebx
	mov 0b-1b(%rax), %ebx
	mov 127(%rax), %ebx
	mov 128(%rax), %ebx
	mov (%rbp), %ebx
	mov (%r13), %ebx
	mov (%rsp), %ebx
	mov (%r12), %ebx
	mov (,%rax,4), %ebx
	mov (%rbp,%rax), %ebx
	mov 0x1234, %eax
	mov x, %ebx
	mov x(%rip), %ebx
	mov x+4(%rip), %ebx
	movb $1, x(%rip)
	cmpl $1000, x(%rip)
	lea (%rax,%rax), %ebx
	test %eax, %ebx
	test $1, %al
	test $1, %eax
	test $1, %ebx
	xchg %eax, %ebx
	xchg %ebx, %eax
	xchg %rax, %rax
	xchg %eax, %eax
	mov %eax, %ebx
	mov.s %eax, %ebx
	movw %ds, %ax
	mov %ds, %eax
	mov %ax, %ds
	mov %eax, %ds
	int $3
	int3
	ret $8
	lretq
	iretq
	sysretq
	syscall
	shl %eax
	shl $1, %eax
	sar $3, %rax
	bt $5, %rax
	in $5, %al
	in (%dx), %eax
	out %al, $0x80
	enter $8, $1
	fldl (%rax)
	fadd %st(1), %st
	fnstcw (%rax)
	fsubp
	vpaddd %ymm8, %ymm1, %ymm2
	vpaddd %ymm1, %ymm8, %ymm2
	vpxor %xmm9, %xmm0, %xmm0
	vpxor %xmm0, %xmm9, %xmm0
	vpsubd %ymm8, %ymm1, %ymm2
	vmovdqa %ymm8, %ymm1
	vmovdqa %ymm1, %ymm8
	vmovups %xmm8, %xmm1
	vmovq %xmm8, %xmm1
	vmovd %xmm8, %eax
	vaddps %ymm8, %ymm1, %ymm2
	vaddsd %xmm8, %xmm1, %xmm2
	vandps %xmm8, %xmm1, %xmm2
	vpand %xmm8, %xmm1, %xmm2
	vpmaddwd %xmm8, %xmm1, %xmm2
	vfmadd231ps %ymm8, %ymm1, %ymm2
	vpaddd %zmm8, %zmm1, %zmm2
	vpaddd 64(%rax), %zmm1, %zmm2
	vpaddd 32(%rax), %zmm1, %zmm2{%k1}{z}
	vpaddd (%rax){1to16}, %zmm1, %zmm2
	vpxord %xmm17, %xmm1, %xmm2
	kmovw %k1, %eax
	movq %xmm0, %rax
	movq %rax, %xmm0
	movd %xmm0, %eax
	movq %xmm0, %xmm1
	movq %xmm0, (%rax)
	movaps %xmm8, %xmm1
	movdqa %xmm1, %xmm8
	pextrw $1, %xmm1, %eax
	pinsrq $1, %rax, %xmm1
	crc32q %rax, %rbx
	endbr64
	nop
	nopl (%rax)
	nopw 8(%rax,%rax)
	pause
	rdfsbase %rax
	invlpg (%rax)
	ltr %ax
	lgdt (%rax)
	sgdt (%rax)
	mov %cr0, %rax
	mov %rax, %cr8
	mov %rax, %db7
	jrcxz 3f
	loop 3f
	jecxz 3f
3:	jmp *%rax
	jmp *x(%rip)
	call *8(%rax)
	call *x(,%rax,8)
	ljmpl *(%rax)
	clac
	stac
	xsave (%rax)
	xsaves64 (%rax)
	invpcid (%rax), %rbx
	early = 0
	later = 9
.set tmp, %rax
	mov tmp, %rbx
.set tmp, %rcx
	mov tmp, %rbx
	add $1, tmp
.if tmp == %rcx
	ret
.endif
.if tmp != %rcx
	int3
.endif
.macro two a b
	.if \a == \b
	nop
	.else
	xchg \a, \b
	.endif
.endm
	two %rax, %rax
	two %rax, %rbx
	two tmp, %rcx
