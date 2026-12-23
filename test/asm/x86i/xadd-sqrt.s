# x86i's hand-written program (CRS23 A7): xadd with one register as both operands (the sum stays), with two parts of one register, and
# with an address in the register it writes; sqrtsd, sqrtss and sqrtpd of a denormal over a NaN, which is no operand of theirs. The
# verdict: exit 0, stdout the CPU's.
# exit: 0
# judge: cpu
# with: lib/hex.s
	.globl	_start
	.text
_start:
	and	$-16, %rsp
	movabs	$0x1122334455667788, %rdi
	mov	%rdi, %rsi
	xadd	%rdi, %rdi
	xadd	%esi, %esi
	call	put_hex2
	movabs	$0x1122334455667788, %rdi
	mov	%rdi, %rax
	xadd	%al, %ah
	mov	%rax, %rsi
	xadd	%di, %di
	call	put_hex2
	lea	cell(%rip), %rax
	mov	%rax, %rbx
	xadd	%rax, (%rax)
	mov	%rax, %rsi
	mov	(%rbx), %rdi
	sub	%rbx, %rdi
	call	put_hex2
	movdqa	nans(%rip), %xmm1
	sqrtsd	small(%rip), %xmm1
	movq	%xmm1, %rdi
	movhlps	%xmm1, %xmm1
	movq	%xmm1, %rsi
	call	put_hex2
	movdqa	nans(%rip), %xmm1
	sqrtss	small(%rip), %xmm1
	movq	%xmm1, %rdi
	movhlps	%xmm1, %xmm1
	movq	%xmm1, %rsi
	call	put_hex2
	movdqa	nans(%rip), %xmm1
	sqrtpd	small(%rip), %xmm1
	movq	%xmm1, %rdi
	movhlps	%xmm1, %xmm1
	movq	%xmm1, %rsi
	call	put_hex2
	mov	$60, %eax
	xor	%edi, %edi
	syscall
	.data
	.p2align 4
cell:	.quad	0x1234
	.p2align 4
nans:	.quad	0xffffffffffffffc1, 0x7ff4000000000001
	# two denormal doubles; the first's low half a denormal single
small:	.quad	0x0005af180002c7b0, 0x0000000000000001
