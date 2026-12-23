# x86i's hand-written program (CRS23 A7): xchg of a register with the memory whose address that register is in, as base and as index,
# at the four sizes; and a load whose fs override stands before an ignored ds or cs one (64 3e, 64 2e), beside the other order: the
# processor takes fs in each. The verdict: exit 0, stdout the CPU's.
# exit: 0
# judge: cpu
# with: lib/hex.s
	.globl	_start
	.text
_start:
	and	$-16, %rsp
	# the address is taken before the register is written
	lea	cells(%rip), %rbx
	xchg	%rbx, (%rbx)
	mov	%rbx, %rdi
	mov	cells(%rip), %rsi
	call	put_hex2
	lea	cells+8(%rip), %rax
	mov	$8, %ecx
	xchg	%ecx, (%rax,%rcx)
	mov	%rcx, %rdi
	mov	cells+16(%rip), %rsi
	call	put_hex2
	lea	cells+24(%rip), %rdx
	xchg	%dx, (%rdx)
	mov	%rdx, %rdi
	mov	cells+24(%rip), %rsi
	call	put_hex2
	lea	cells+32(%rip), %rax
	mov	$8, %ecx
	xchg	%cl, (%rax,%rcx)
	mov	%rcx, %rdi
	mov	cells+40(%rip), %rsi
	call	put_hex2
	# fs, then a segment that 64-bit mode ignores
	mov	$158, %eax
	mov	$0x1002, %edi
	lea	cells+48(%rip), %rsi
	syscall
	xor	%ebx, %ebx
	.byte	0x64, 0x3e, 0x48, 0x8b, 0x3b
	.byte	0x3e, 0x64, 0x48, 0x8b, 0x73, 0x08
	call	put_hex2
	.byte	0x64, 0x2e, 0x48, 0x8b, 0x3b
	mov	%fs:8(%rbx), %rsi
	call	put_hex2
	mov	$60, %eax
	xor	%edi, %edi
	syscall
	.data
	.p2align 3
cells:	.quad	0x1111111111111111, 0x2222222222222222, 0x3333333333333333, 0x4444444444444444
	.quad	0x5555555555555555, 0x6666666666666666, 0x7777777777777777, 0x8888888888888888
