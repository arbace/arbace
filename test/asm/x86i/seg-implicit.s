# x86i's hand-written program (CRS23 A7's review): an fs prefix on an instruction whose address no operand names, xlatb and maskmovdqu, in both
# orders with a segment that 64-bit mode ignores; and push of fs and gs, 64 and 16 bits, whose selectors Linux leaves 0. The verdict: exit 0,
# stdout the CPU's.
# exit: 0
# judge: cpu
# with: lib/hex.s
	.globl	_start
	.text
_start:
	and	$-16, %rsp
	mov	$158, %eax
	mov	$0x1002, %edi
	lea	cells(%rip), %rsi
	syscall
	# xlatb: fs:[rbx + al]
	mov	$8, %ebx
	mov	$-0xfd, %rax
	.byte	0x64, 0xd7
	mov	%rax, %rdi
	mov	$-0xfc, %rax
	.byte	0x64, 0x3e, 0xd7
	mov	%rax, %rsi
	call	put_hex2
	# maskmovdqu: at fs:[rdi]
	movdqu	bytes(%rip), %xmm0
	movdqu	masks(%rip), %xmm1
	mov	$16, %edi
	.byte	0x64, 0x66, 0x0f, 0xf7, 0xc1
	mov	cells+16(%rip), %rdi
	mov	cells+24(%rip), %rsi
	call	put_hex2
	# the selectors
	mov	%rsp, %r12
	push	$-1
	push	$-1
	pop	%rax
	pop	%rax
	.byte	0x0f, 0xa0
	.byte	0x0f, 0xa8
	mov	(%rsp), %rdi
	mov	8(%rsp), %rsi
	call	put_hex2
	push	$-1
	.byte	0x66, 0x0f, 0xa0
	.byte	0x66, 0x0f, 0xa8
	mov	%r12, %rsi
	sub	%rsp, %rsi
	mov	(%rsp), %rdi
	mov	%r12, %rsp
	call	put_hex2
	mov	$60, %eax
	xor	%edi, %edi
	syscall
	.data
	.p2align 3
cells:	.quad	0x1122334455667788, 0x99aabbccddeeff00, 0x3333333333333333, 0x4444444444444444
bytes:	.quad	0x0102030405060708, 0x090a0b0c0d0e0f10
masks:	.quad	0x8000ff007f808000, 0x00800080ff010080
