# x86i's hand-written program (queue 633, N13; doc/asm/AMD64.md §10): the AVX families' VEX forms and SSE4.1's blendps, the
# instructions MLIR's inline-asm runs execute (vaddps, vblendps, vmovdqu) with their other VEX forms: vaddps at 256 and 128 bits
# from registers and from memory, a VEX write's bits above its width zeroed, vblendps at both widths from a register and from
# memory, blendps keeping the bits above 128, vmovdqu's loads and stores at unaligned addresses and its two register forms (0F 6F
# as the assembler writes it, 0F 7F by bytes). Each result stored, held to the value the SDM's definitions give (the data below,
# computed by hand: IEEE single additions rounded to nearest, a denormal kept, an overflow to infinity) and written as hex. The
# verdict: exit 0 (a check that fails exits with its number), stdout the CPU's.
# exit: 0
# judge: cpu
# with: lib/hex.s
	.globl	_start
	.text
_start:
	and	$-16, %rsp
	# 1: vaddps ymm from registers
	vmovdqu	fa(%rip), %ymm1
	vmovdqu	fb(%rip), %ymm2
	vaddps	%ymm2, %ymm1, %ymm0
	vmovdqu	%ymm0, out(%rip)
	lea	sum(%rip), %rsi
	mov	$32, %edx
	mov	$1, %ecx
	call	check
	# 2: vaddps ymm with a memory source
	vaddps	fb(%rip), %ymm1, %ymm3
	vmovdqu	%ymm3, out(%rip)
	lea	sum(%rip), %rsi
	mov	$32, %edx
	mov	$2, %ecx
	call	check
	# 3: vaddps xmm (VEX.128): the destination's bits 255:128 zeroed
	vmovdqu	ones(%rip), %ymm4
	vaddps	%xmm2, %xmm1, %xmm4
	vmovdqu	%ymm4, out(%rip)
	lea	want3(%rip), %rsi
	mov	$32, %edx
	mov	$3, %ecx
	call	check
	# 4: vblendps ymm, imm 0xcc: lanes 2, 3, 6 and 7 from the second source
	vblendps	$0xcc, %ymm2, %ymm1, %ymm5
	vmovdqu	%ymm5, out(%rip)
	lea	blendcc(%rip), %rsi
	mov	$32, %edx
	mov	$4, %ecx
	call	check
	# 5: vblendps xmm from memory, imm 0x5: the bits above 128 zeroed
	vmovdqu	ones(%rip), %ymm6
	vblendps	$0x5, fb(%rip), %xmm1, %xmm6
	vmovdqu	%ymm6, out(%rip)
	lea	want5(%rip), %rsi
	mov	$32, %edx
	mov	$5, %ecx
	call	check
	# 6: blendps (SSE4.1, legacy encoding) after movups: the bits above 128 kept
	vmovdqu	ones(%rip), %ymm7
	movups	fa(%rip), %xmm7
	blendps	$0x3, %xmm2, %xmm7
	vmovdqu	%ymm7, out(%rip)
	lea	want6(%rip), %rsi
	mov	$32, %edx
	mov	$6, %ecx
	call	check
	# 7: vmovdqu at unaligned addresses: an xmm load from fa + 4 (VEX.128: the upper half zeroed), a ymm store to out + 1
	vmovdqu	ones(%rip), %ymm8
	vmovdqu	fa+4(%rip), %xmm8
	lea	out(%rip), %rdi
	xor	%eax, %eax
	mov	$64, %ecx
	rep stosb
	vmovdqu	%ymm8, out+1(%rip)
	lea	want7(%rip), %rsi
	mov	$33, %edx
	mov	$7, %ecx
	call	check
	# 8: the register moves: 0F 6F (the assembler's), then 0F 7F (vmovdqu %ymm3, %ymm2 by its bytes: VEX.256.F3.0F 7F /r)
	vmovdqu	%ymm1, %ymm3
	.byte	0xc5, 0xfe, 0x7f, 0xda
	vmovdqu	%ymm2, out(%rip)
	lea	fa(%rip), %rsi
	mov	$32, %edx
	mov	$8, %ecx
	call	check
	xor	%edi, %edi
	call	sys_exit

# check(rsi = the value wanted, rdx = its length, rcx = the check's number): out's first rdx bytes held to it, exit with the
# number when they differ; else out written as hex (put_mem)
	.type	check,@function
check:
	push	%rcx
	push	%rdx
	lea	out(%rip), %rdi
	mov	%rdx, %rcx
	repe cmpsb
	pop	%rsi
	pop	%rdi
	jne	1f
	lea	out(%rip), %rdi
	jmp	put_mem
1:	call	sys_exit
	.size	check, .-check

	.data
	.p2align	5
fa:
	.long	0x3fc00000, 0xc0000000, 0x40500000, 0x42c80000
	.long	0x3dcccccd, 0x501502f9, 0x80000000, 0x40e00000
fb:
	.long	0x40200000, 0x40000000, 0xc0500000, 0x3f000000
	.long	0x3e4ccccd, 0x3f800000, 0x00000000, 0x322bcc77
sum:
	.long	0x40800000, 0x00000000, 0x00000000, 0x42c90000
	.long	0x3e99999a, 0x501502f9, 0x00000000, 0x40e00000
ones:
	.long	0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff
	.long	0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff
want3:
	.long	0x40800000, 0x00000000, 0x00000000, 0x42c90000
	.long	0x00000000, 0x00000000, 0x00000000, 0x00000000
blendcc:
	.long	0x3fc00000, 0xc0000000, 0xc0500000, 0x3f000000
	.long	0x3dcccccd, 0x501502f9, 0x00000000, 0x322bcc77
want5:
	.long	0x40200000, 0xc0000000, 0xc0500000, 0x42c80000
	.long	0x00000000, 0x00000000, 0x00000000, 0x00000000
want6:
	.long	0x40200000, 0x40000000, 0x40500000, 0x42c80000
	.long	0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff
want7:
	.byte	0x00, 0x00, 0x00, 0x00, 0xc0, 0x00, 0x00, 0x50, 0x40, 0x00, 0x00, 0xc8, 0x42, 0xcd, 0xcc, 0xcc
	.byte	0x3d, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
	.byte	0x00
	.bss
	.p2align	6
out:
	.zero	64
