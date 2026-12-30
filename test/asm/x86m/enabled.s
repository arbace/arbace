# Vector instructions whose state the kernel has not switched on, or has marked as another task's. Each line: the exception and its error code, 0xffff none.
# By the second reader (2026-12-28); this host's processor says the same in the lockstep.
# with: lib/pc.s
# stdout: "SSE, CR0.TS 0000000000000007 0000000000000000\n"
# stdout: "SSE, CR0.EM 0000000000000006 0000000000000000\n"
# stdout: "SSE, CR4.OSFXSR 0 0000000000000006 0000000000000000\n"
# stdout: "AVX, CR4.OSXSAVE 0 0000000000000006 0000000000000000\n"
# stdout: "AVX, XCR0 3 0000000000000006 0000000000000000\n"
# stdout: "AVX, XCR0 7, CR0.TS 0000000000000007 0000000000000000\n"
# stdout: "AVX, XCR0 7 000000000000ffff\n"
# stdout: "end\n"
	.globl	_start
	.text
	.macro	T text, insn:vararg
	.pushsection .rodata
8:	.asciz	"\text"
	.popsection
	lea	8b(%rip), %rdi
	call	say
	lea	9f(%rip), %rax
	mov	%rax, resume(%rip)
	\insn
9:	call	note
	.endm
	.macro	cr n, on, off
	mov	%cr\n, %rax
	or	$\on, %rax
	and	$~\off, %rax
	mov	%rax, %cr\n
	.endm
	.macro	xcr0 v
	xor	%ecx, %ecx
	xor	%edx, %edx
	mov	$\v, %eax
	xsetbv
	.endm
_start:	call	pc_init
	cr	4, 0x600, 0x40000
	cr	0, 8, 4
	T "SSE, CR0.TS", addps %xmm1, %xmm2
	cr	0, 4, 8
	T "SSE, CR0.EM", addps %xmm1, %xmm2
	cr	0, 0, 12
	cr	4, 0, 0x200
	T "SSE, CR4.OSFXSR 0", addps %xmm1, %xmm2
	cr	4, 0x200, 0
	T "AVX, CR4.OSXSAVE 0", vaddps %ymm1, %ymm2, %ymm3
	cr	4, 0x40000, 0
	xcr0	3
	T "AVX, XCR0 3", vaddps %ymm1, %ymm2, %ymm3
	xcr0	7
	cr	0, 8, 0
	T "AVX, XCR0 7, CR0.TS", vaddps %ymm1, %ymm2, %ymm3
	clts
	T "AVX, XCR0 7", vaddps %ymm1, %ymm2, %ymm3
	jmp	finish
