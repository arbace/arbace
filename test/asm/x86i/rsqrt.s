# x86i's hand-written program (queue 633, 633-D22 (a); doc/asm/AMD64.md §11, doc/mlir/MLIRI.md §17): the reciprocal square root
# approximations, x86i's port of VRSQRTPS as recorded on the main host's AMD EPYC 7763 (test/mlir/rsqrt/vrsqrtps-zen3.edn):
# vrsqrtps at 256 bits from a register (rsqrt.mlir#1's inputs 0.125 .. 16) and from memory (the special values: the zeros, a
# denormal, a negative, the infinities, a quiet NaN with a payload, a signalling NaN), at 128 bits (the bits above zeroed), rsqrtps
# (legacy SSE: the bits above 128 kept) from a register and from aligned memory, rsqrtss (lanes 1-3 and the bits above kept),
# vrsqrtss (lanes 1-3 from the first source, the bits above zeroed) from a register and from memory, and MXCSR unchanged after
# them (no flag raised, even by the signalling NaN). Each result held to the record's: its specials rows (+0, -0, a denormal, -1,
# +inf, -inf, the NaNs, 1, 4, the smallest normal, the largest normal) and its table's entries with the exponent rule for the
# others. The record is one CPU's; the lockstep host may be another's: no CPU run, no lockstep; the verdict, exit 0 (a check that
# fails exits with its number; nothing is written), judges it alone.
# exit: 0
# cpu: none
	.globl	_start
	.text
_start:
	and	$-16, %rsp
	# 1: vrsqrtps ymm from a register: 0.125, 0.25, 0.5, 1, 2, 4, 8, 16
	vmovdqu	pow(%rip), %ymm1
	vrsqrtps	%ymm1, %ymm0
	vmovdqu	%ymm0, out(%rip)
	lea	rpow(%rip), %rsi
	mov	$32, %edx
	mov	$1, %ecx
	call	check
	# 2: vrsqrtps ymm from memory: the special values
	vrsqrtps	spec(%rip), %ymm2
	vmovdqu	%ymm2, out(%rip)
	lea	rspec(%rip), %rsi
	mov	$32, %edx
	mov	$2, %ecx
	call	check
	# 3: vrsqrtps xmm (VEX.128): the bits 255:128 zeroed
	vmovdqu	ones(%rip), %ymm3
	vrsqrtps	%xmm1, %xmm3
	vmovdqu	%ymm3, out(%rip)
	lea	want3(%rip), %rsi
	mov	$32, %edx
	mov	$3, %ecx
	call	check
	# 4: rsqrtps (legacy SSE) from a register: the bits above 128 kept
	vmovdqu	ones(%rip), %ymm4
	vmovdqu	more(%rip), %xmm5
	rsqrtps	%xmm5, %xmm4
	vmovdqu	%ymm4, out(%rip)
	lea	want4(%rip), %rsi
	mov	$32, %edx
	mov	$4, %ecx
	call	check
	# 5: rsqrtps from aligned memory
	rsqrtps	more+16(%rip), %xmm6
	vmovdqu	%xmm6, out(%rip)
	lea	want5(%rip), %rsi
	mov	$16, %edx
	mov	$5, %ecx
	call	check
	# 6: rsqrtss: the low lane replaced, lanes 1-3 and the bits above kept
	vmovdqu	ones(%rip), %ymm7
	rsqrtss	%xmm1, %xmm7
	vmovdqu	%ymm7, out(%rip)
	lea	want6(%rip), %rsi
	mov	$32, %edx
	mov	$6, %ecx
	call	check
	# 7: vrsqrtss from a register: lanes 1-3 from the first source, the bits above zeroed
	vmovdqu	ones(%rip), %ymm8
	vrsqrtss	%xmm5, %xmm1, %xmm8
	vmovdqu	%ymm8, out(%rip)
	lea	want7(%rip), %rsi
	mov	$32, %edx
	mov	$7, %ecx
	call	check
	# 8: vrsqrtss from memory (m32: 100.0)
	vrsqrtss	more+8(%rip), %xmm1, %xmm9
	vmovdqu	%xmm9, out(%rip)
	lea	want8(%rip), %rsi
	mov	$16, %edx
	mov	$8, %ecx
	call	check
	# 9: MXCSR after them all: 0x1f80, no flag raised
	stmxcsr	out(%rip)
	lea	mxcsr(%rip), %rsi
	mov	$4, %edx
	mov	$9, %ecx
	call	check
	xor	%edi, %edi
	jmp	sys_exit

# check(rsi = the value wanted, rdx = its length, rcx = the check's number): out's first rdx bytes held to it, exit with the
# number when they differ
	.type	check,@function
check:
	lea	out(%rip), %rdi
	xchg	%rcx, %rdx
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
	.p2align	5
pow:
	.long	0x3e000000, 0x3e800000, 0x3f000000, 0x3f800000
	.long	0x40000000, 0x40800000, 0x41000000, 0x41800000
rpow:
	.long	0x40350000, 0x3ffff800, 0x3fb50000, 0x3f7ff800
	.long	0x3f350000, 0x3efff800, 0x3eb50000, 0x3e7ff800
spec:
	.long	0x00000000, 0x80000000, 0x00012345, 0xbf800000
	.long	0x7f800000, 0xff800000, 0x7fc12345, 0x7fa00000
rspec:
	.long	0x7f800000, 0xff800000, 0x7f800000, 0xffc00000
	.long	0x00000000, 0xffc00000, 0x7fc12345, 0x7fe00000
more:
	.long	0x3fc00000, 0x40400000, 0x42c80000, 0x3dcccccd
	.long	0x7f7fffff, 0x00800000, 0x3f9e0419, 0x4479c000
ones:
	.long	0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff
	.long	0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff
want3:
	.long	0x40350000, 0x3ffff800, 0x3fb50000, 0x3f7ff800
	.long	0x00000000, 0x00000000, 0x00000000, 0x00000000
want4:
	.long	0x3f510800, 0x3f13c800, 0x3dccc800, 0x404a6800
	.long	0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff
want5:
	.long	0x1f800000, 0x5efff800, 0x3f666800, 0x3d019800
want6:
	.long	0x40350000, 0xffffffff, 0xffffffff, 0xffffffff
	.long	0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff
want7:
	.long	0x3f510800, 0x3e800000, 0x3f000000, 0x3f800000
	.long	0x00000000, 0x00000000, 0x00000000, 0x00000000
want8:
	.long	0x3dccc800, 0x3e800000, 0x3f000000, 0x3f800000
mxcsr:
	.long	0x00001f80
	.bss
	.p2align	6
out:
	.zero	64
