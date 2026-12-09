# x86i's hand-written program (queue 633, N13; doc/asm/AMD64.md §10): the AVX families' EVEX forms (AVX-512F, BW, DQ, VL), the
# instructions MLIR's inline-asm runs execute (vaddps, vmovdqu32) with their other EVEX forms and the mask registers' moves:
# vaddps at 512 bits from registers, merge- and zero-masked, with the embedded broadcast {1to16} and the embedded rounding
# {rn-sae}, at 256 and 128 bits in the registers above 15 (an EVEX write's bits above its width zeroed, merge-masked too);
# vmovdqu8, 16, 32 and 64 masked: loads, stores and moves, and a masked load and store over the end of a mapping (the masked-off
# elements' faults suppressed); kmovb, kmovw, kmovd and kmovq between mask registers, general registers and memory (zero-extended).
# Each result held to the value the SDM's definitions give (the data below, computed by hand: IEEE single additions rounded to
# nearest, a denormal kept, an overflow to infinity). This host's CPU has no AVX-512 (doc/asm/AMD64-SURVEY.md, "What the CPU
# cannot run"): no CPU run, no lockstep; the verdict, exit 0 (a check that fails exits with its number), judges it alone.
# exit: 0
# cpu: none
	.globl	_start
	.text
_start:
	and	$-16, %rsp
	vmovdqu32	fa(%rip), %zmm1
	vmovdqu32	fb(%rip), %zmm2
	# 1: vaddps zmm from registers
	vaddps	%zmm2, %zmm1, %zmm0
	vmovdqu32	%zmm0, out(%rip)
	lea	sum(%rip), %rsi
	mov	$1, %ecx
	call	check
	# 2: merge-masked: k1 = 0x0ff0, the other lanes the destination's
	mov	$0x0ff0, %eax
	kmovw	%eax, %k1
	vmovdqu32	pat(%rip), %zmm3
	vaddps	%zmm2, %zmm1, %zmm3 {%k1}
	vmovdqu32	%zmm3, out(%rip)
	lea	want2(%rip), %rsi
	mov	$2, %ecx
	call	check
	# 3: zero-masked
	vmovdqu32	pat(%rip), %zmm4
	vaddps	%zmm2, %zmm1, %zmm4 {%k1} {z}
	vmovdqu32	%zmm4, out(%rip)
	lea	want3(%rip), %rsi
	mov	$3, %ecx
	call	check
	# 4: the embedded broadcast: fb's first element added to each of fa's
	vaddps	fb(%rip){1to16}, %zmm1, %zmm5
	vmovdqu32	%zmm5, out(%rip)
	lea	sumbc(%rip), %rsi
	mov	$4, %ecx
	call	check
	# 5: the embedded rounding {rn-sae}
	vaddps	{rn-sae}, %zmm2, %zmm1, %zmm6
	vmovdqu32	%zmm6, out(%rip)
	lea	sum(%rip), %rsi
	mov	$5, %ecx
	call	check
	# 6: EVEX.256 in the registers above 15: the bits 511:256 zeroed
	vmovdqu32	pat(%rip), %zmm16
	vmovdqu32	fa(%rip), %ymm17
	vmovdqu32	fb(%rip), %ymm18
	vaddps	%ymm18, %ymm17, %ymm16
	vmovdqu32	%zmm16, out(%rip)
	lea	want6(%rip), %rsi
	mov	$6, %ecx
	call	check
	# 7: EVEX.128 merge-masked (k2 = 0x5): lanes 1 and 3 the destination's, the bits 511:128 zeroed
	mov	$5, %eax
	kmovw	%eax, %k2
	vmovdqu32	pat(%rip), %zmm16
	vaddps	%xmm18, %xmm17, %xmm16 {%k2}
	vmovdqu32	%zmm16, out(%rip)
	lea	want7(%rip), %rsi
	mov	$7, %ecx
	call	check
	# 8: a masked load and store over a mapping's end (k3 = 0xf: 16 bytes in the page, the rest in an unmapped one)
	mov	$9, %eax
	xor	%edi, %edi
	mov	$8192, %esi
	mov	$3, %edx
	mov	$0x22, %r10d
	mov	$-1, %r8
	xor	%r9d, %r9d
	syscall
	mov	%rax, %rbx
	mov	$11, %eax
	lea	4096(%rbx), %rdi
	mov	$4096, %esi
	syscall
	mov	$0xf, %eax
	kmovw	%eax, %k3
	vmovdqu32	%zmm1, 4080(%rbx) {%k3}
	vmovdqu32	4080(%rbx), %zmm7 {%k3} {z}
	vmovdqu32	%zmm7, out(%rip)
	lea	want8(%rip), %rsi
	mov	$8, %ecx
	call	check
	# 9: vmovdqu64 masked store (k4 = 0x81): quadwords 0 and 7 written, the others as they were
	vmovdqu32	pat(%rip), %zmm8
	vmovdqu64	%zmm8, out(%rip)
	mov	$0x81, %eax
	kmovb	%eax, %k4
	vmovdqu64	%zmm1, out(%rip) {%k4}
	lea	want9(%rip), %rsi
	mov	$9, %ecx
	call	check
	# 10: vmovdqu8 zero-masked load, a 64-bit mask (kmovq)
	mov	$0x00ff00ff00ff00ff, %rax
	kmovq	%rax, %k5
	vmovdqu8	fa(%rip), %zmm9 {%k5} {z}
	vmovdqu32	%zmm9, out(%rip)
	lea	want10(%rip), %rsi
	mov	$10, %ecx
	call	check
	# 11: vmovdqu16 merge-masked register move, a 32-bit mask (kmovd)
	mov	$0xaaaaaaaa, %eax
	kmovd	%eax, %k6
	vmovdqu32	pat(%rip), %zmm10
	vmovdqu16	%zmm1, %zmm10 {%k6}
	vmovdqu32	%zmm10, out(%rip)
	lea	want11(%rip), %rsi
	mov	$11, %ecx
	call	check
	# 12: the mask moves: kmovq from rax, kmovb k to k (zero-extended), kmovw and kmovd to general registers, kmovw through memory
	mov	$0x123456789abcdef0, %rax
	kmovq	%rax, %k1
	kmovb	%k1, %k2
	kmovq	%k2, %rbx
	cmp	$0xf0, %rbx
	jne	12f
	kmovw	%k1, %ecx
	cmp	$0xdef0, %rcx
	jne	12f
	kmovd	%k1, %edx
	mov	$0x9abcdef0, %r8d
	cmp	%r8, %rdx
	jne	12f
	kmovw	%k1, kbuf(%rip)
	kmovw	kbuf(%rip), %k7
	kmovq	%k7, %rsi
	cmp	$0xdef0, %rsi
	jne	12f
	kmovq	%k1, kbuf(%rip)
	cmp	kbuf(%rip), %rax
	jne	12f
	xor	%edi, %edi
	jmp	sys_exit
12:	mov	$12, %edi
	jmp	sys_exit

# check(rsi = the 64 bytes wanted, rcx = the check's number): out held to them, exit with the number when they differ
	.type	check,@function
check:
	lea	out(%rip), %rdi
	mov	%rcx, %rdx
	mov	$64, %ecx
	repe cmpsb
	jne	1f
	ret
1:	mov	%rdx, %rdi
	jmp	sys_exit
	.size	check, .-check

	.type	sys_exit,@function
sys_exit:
	mov	$60, %eax
	syscall
	hlt
	.size	sys_exit, .-sys_exit

	.data
	.p2align	6
fa:
	.long	0x3fc00000, 0xc0000000, 0x40500000, 0x42c80000
	.long	0x3dcccccd, 0x501502f9, 0x80000000, 0x40e00000
	.long	0x3e99999a, 0xbf800000, 0x00080000, 0x7f7fc99e
	.long	0xc0b00000, 0x3f400000, 0x44800000, 0x80000000
fb:
	.long	0x40200000, 0x40000000, 0xc0500000, 0x3f000000
	.long	0x3e4ccccd, 0x3f800000, 0x00000000, 0x322bcc77
	.long	0x3f19999a, 0xbf800000, 0x00080000, 0x7f7fc99e
	.long	0x40b00000, 0x3e000000, 0xc4800000, 0x80000000
sum:
	.long	0x40800000, 0x00000000, 0x00000000, 0x42c90000
	.long	0x3e99999a, 0x501502f9, 0x00000000, 0x40e00000
	.long	0x3f666667, 0xc0000000, 0x00100000, 0x7f800000
	.long	0x00000000, 0x3f600000, 0x00000000, 0x80000000
sumbc:
	.long	0x40800000, 0x3f000000, 0x40b80000, 0x42cd0000
	.long	0x40266666, 0x501502f9, 0x40200000, 0x41180000
	.long	0x40333333, 0x3fc00000, 0x40200000, 0x7f7fc99e
	.long	0xc0400000, 0x40500000, 0x44805000, 0x40200000
pat:
	.long	0x11111111, 0x22222222, 0x33333333, 0x44444444
	.long	0x55555555, 0x66666666, 0x77777777, 0x88888888
	.long	0x99999999, 0xaaaaaaaa, 0xbbbbbbbb, 0xcccccccc
	.long	0xdddddddd, 0xeeeeeeee, 0xffffffff, 0x11111111
want2:
	.long	0x11111111, 0x22222222, 0x33333333, 0x44444444
	.long	0x3e99999a, 0x501502f9, 0x00000000, 0x40e00000
	.long	0x3f666667, 0xc0000000, 0x00100000, 0x7f800000
	.long	0xdddddddd, 0xeeeeeeee, 0xffffffff, 0x11111111
want3:
	.long	0x00000000, 0x00000000, 0x00000000, 0x00000000
	.long	0x3e99999a, 0x501502f9, 0x00000000, 0x40e00000
	.long	0x3f666667, 0xc0000000, 0x00100000, 0x7f800000
	.long	0x00000000, 0x00000000, 0x00000000, 0x00000000
want6:
	.long	0x40800000, 0x00000000, 0x00000000, 0x42c90000
	.long	0x3e99999a, 0x501502f9, 0x00000000, 0x40e00000
	.long	0x00000000, 0x00000000, 0x00000000, 0x00000000
	.long	0x00000000, 0x00000000, 0x00000000, 0x00000000
want7:
	.long	0x40800000, 0x22222222, 0x00000000, 0x44444444
	.long	0x00000000, 0x00000000, 0x00000000, 0x00000000
	.long	0x00000000, 0x00000000, 0x00000000, 0x00000000
	.long	0x00000000, 0x00000000, 0x00000000, 0x00000000
want8:
	.long	0x3fc00000, 0xc0000000, 0x40500000, 0x42c80000
	.long	0x00000000, 0x00000000, 0x00000000, 0x00000000
	.long	0x00000000, 0x00000000, 0x00000000, 0x00000000
	.long	0x00000000, 0x00000000, 0x00000000, 0x00000000
want9:
	.long	0x3fc00000, 0xc0000000, 0x33333333, 0x44444444
	.long	0x55555555, 0x66666666, 0x77777777, 0x88888888
	.long	0x99999999, 0xaaaaaaaa, 0xbbbbbbbb, 0xcccccccc
	.long	0xdddddddd, 0xeeeeeeee, 0x44800000, 0x80000000
want10:
	.long	0x3fc00000, 0xc0000000, 0x00000000, 0x00000000
	.long	0x3dcccccd, 0x501502f9, 0x00000000, 0x00000000
	.long	0x3e99999a, 0xbf800000, 0x00000000, 0x00000000
	.long	0xc0b00000, 0x3f400000, 0x00000000, 0x00000000
want11:
	.long	0x3fc01111, 0xc0002222, 0x40503333, 0x42c84444
	.long	0x3dcc5555, 0x50156666, 0x80007777, 0x40e08888
	.long	0x3e999999, 0xbf80aaaa, 0x0008bbbb, 0x7f7fcccc
	.long	0xc0b0dddd, 0x3f40eeee, 0x4480ffff, 0x80001111
	.bss
	.p2align	6
out:
	.zero	64
kbuf:
	.zero	8
