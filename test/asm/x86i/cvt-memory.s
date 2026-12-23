# x86i's hand-written program (CRS23 A7): a floating value in memory to an integer register (cvtsd2si, cvttsd2si, cvtss2si, cvttss2si),
# at 32 and 64 bits: in range, halfway, too large, and a NaN. No operand of these is an XMM register. The verdict: exit 0, stdout the
# CPU's.
# exit: 0
# judge: cpu
# with: lib/hex.s
	.globl	_start
	.text
_start:
	and	$-16, %rsp
	xor	%ebx, %ebx
1:	lea	doubles(%rip), %rax
	mov	$-1, %rdi
	mov	$-1, %rsi
	cvtsd2si	(%rax,%rbx,8), %edi
	cvttsd2si	(%rax,%rbx,8), %esi
	call	put_hex2
	lea	doubles(%rip), %rax
	cvtsd2siq	(%rax,%rbx,8), %rdi
	cvttsd2siq	(%rax,%rbx,8), %rsi
	call	put_hex2
	lea	singles(%rip), %rax
	mov	$-1, %rdi
	mov	$-1, %rsi
	cvtss2si	(%rax,%rbx,4), %edi
	cvttss2si	(%rax,%rbx,4), %esi
	call	put_hex2
	lea	singles(%rip), %rax
	cvtss2siq	(%rax,%rbx,4), %rdi
	cvttss2siq	(%rax,%rbx,4), %rsi
	call	put_hex2
	inc	%ebx
	cmp	$6, %ebx
	jne	1b
	mov	$60, %eax
	xor	%edi, %edi
	syscall
	.section .rodata
	.p2align 3
	# 2.5, -3.5, 2^31 - 0.5, 2^40, 2^70, NaN
doubles: .quad	0x4004000000000000, 0xc00c000000000000, 0x41dfffffffe00000, 0x4270000000000000, 0x4450000000000000, 0x7ff8000000000001
	# 2.5, -3.5, 2^31, 2^40, 2^70, NaN
singles: .long	0x40200000, 0xc0600000, 0x4f000000, 0x53800000, 0x62800000, 0x7fc00001
