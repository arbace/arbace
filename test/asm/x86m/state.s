# The processor's state (doc/asm/KERNEL-EMU-SURVEY.md, KE1): the tables' registers, what the control and model registers refuse, the bases
# of FS and GS, the stores and restores of the vector state.
# with: lib/pc.s
# stdout: "tables 000000000000006f 0000000000000000 0000000000000fff 0000000000000040 0000000000000000 0000000000000010 0000000000000018 000000000000008b\n"
# stdout: "cr4 000000000000000d 0000000000000000\n"
# stdout: "cr4, PAE 000000000000000d 0000000000000000\n"
# stdout: "cr0 000000000000000d 0000000000000000\n"
# stdout: "efer 000000000000000d 0000000000000000\n"
# stdout: "xsetbv 0000000000000006 0000000000000000\n"
# stdout: "bases 0000123433334444 ffff800055556666 0000000033334444 0000000000000077 0000000000000000\n"
# stdout: "wrfsbase 000000000000000d 0000000000000000\n"
# stdout: "xcr0 000000000000000d 0000000000000000\n"
# stdout: "xsave 0000000000000007 0000000000000002 0000000000000000 0123456789abcdef 0000000000001f80 0123456789abcdef 0000000000000000 0000000000000000\n"
# stdout: "xsavec 8000000000000007 1020304050607080\n"
# stdout: "xrstor 000000000000000d 0000000000000000\n"
# stdout: "ldmxcsr 000000000000000d 0000000000000000\n"
# stdout: "fxsave 0000000000001f81 000000000000037f\n"
# stdout: "end\n"
	.globl	_start
	.text
	.macro	try text, at
	lea	\at(%rip), %rax
	mov	%rax, resume(%rip)
	lea	\text(%rip), %rdi
	call	say
	.endm
	.macro	title text
	lea	\text(%rip), %rdi
	call	say
	.endm
_start:
	call	pc_init
	title	s_tables
	sgdt	area(%rip)
	movzwl	area(%rip), %edi
	call	hex
	mov	area+2(%rip), %rdi
	lea	gdt(%rip), %rax
	sub	%rax, %rdi
	call	hex
	sidt	area(%rip)
	movzwl	area(%rip), %edi
	call	hex
	str	%edi
	call	hex
	sldt	%edi
	call	hex
	mov	%cs, %edi
	call	hex
	mov	%ss, %edi
	call	hex
	movzbl	gdt+0x45(%rip), %edi		# the TSS's descriptor, busy now
	call	hex
	call	nl

	try	s_cr4, 1f			# a reserved bit
	mov	%cr4, %rax
	bts	$31, %rax
	mov	%rax, %cr4
1:	call	note
	try	s_cr4pae, 1f			# long mode without PAE
	mov	%cr4, %rax
	btr	$5, %rax
	mov	%rax, %cr4
1:	call	note
	try	s_cr0, 1f			# paging without protection
	mov	%cr0, %rax
	btr	$0, %rax
	mov	%rax, %cr0
1:	call	note
	try	s_efer, 1f			# a reserved bit
	mov	$0xc0000080, %ecx
	rdmsr
	bts	$3, %eax
	wrmsr
1:	call	note
	try	s_xsetbv0, 1f			# before CR4.OSXSAVE
	xor	%ecx, %ecx
	mov	$7, %eax
	xor	%edx, %edx
	xsetbv
1:	call	note

	# FS and GS
	title	s_bases
	mov	%cr4, %rax
	or	$0x50600, %rax			# FSGSBASE, OSXSAVE, OSFXSR, OSXMMEXCPT
	mov	%rax, %cr4
	mov	$0xc0000101, %ecx
	movabs	$0x1111222233334444, %rax	# not canonical: only the low half goes below
	mov	$0x00001234, %edx
	wrmsr
	mov	$0xc0000102, %ecx
	mov	$0x55556666, %eax
	mov	$0xffff8000, %edx
	wrmsr
	rdgsbase %rdi
	call	hex
	swapgs
	rdgsbase %rdi
	call	hex
	rdmsr
	mov	%eax, %edi
	call	hex
	lea	area(%rip), %rax
	wrfsbase %rax
	movq	$0x77, area+8(%rip)
	mov	%fs:8, %rdi
	call	hex
	mov	$0x18, %eax			# a selector loads the descriptor's base
	mov	%eax, %fs
	rdfsbase %rdi
	call	hex
	call	nl
	try	s_wrfs, 1f
	movabs	$0x8000000000000000, %rax
	wrfsbase %rax
1:	call	note

	# the vector state
	try	s_xcr, 1f			# the x87 state cannot be left out
	xor	%ecx, %ecx
	mov	$6, %eax
	xor	%edx, %edx
	xsetbv
1:	call	note
	title	s_xsave
	xor	%ecx, %ecx
	mov	$7, %eax
	xor	%edx, %edx
	xsetbv
	xgetbv
	mov	%eax, %edi
	call	hex
	fninit
	movabs	$0x0123456789abcdef, %rax
	movq	%rax, %xmm3
	pxor	%xmm5, %xmm5
	mov	$7, %eax
	xor	%edx, %edx
	xsave64	area(%rip)
	mov	area+512(%rip), %rdi		# in use: at least the SSE state
	and	$2, %edi
	call	hex
	mov	area+520(%rip), %rdi
	call	hex
	mov	area+160+48(%rip), %rdi
	call	hex
	mov	area+24(%rip), %edi
	call	hex
	pxor	%xmm3, %xmm3
	movq	%rax, %xmm5
	xrstor64 area(%rip)
	movq	%xmm3, %rdi
	call	hex
	movq	%xmm5, %rdi
	call	hex
	movq	$0, area+512(%rip)		# nothing in use: the state as it is at the start
	xrstor64 area(%rip)
	movq	%xmm3, %rdi
	call	hex
	call	nl
	title	s_xsavec
	movabs	$0x1020304050607080, %rax
	movq	%rax, %xmm9
	mov	$7, %eax
	xsavec64 area(%rip)
	mov	area+520(%rip), %rdi
	call	hex
	pxor	%xmm9, %xmm9
	xrstor64 area(%rip)
	movq	%xmm9, %rdi
	call	hex
	call	nl
	try	s_xhead, 1f			# a header no save writes
	movq	$0x100, area+512(%rip)
	movq	$0, area+520(%rip)
	mov	$7, %eax
	xrstor64 area(%rip)
1:	call	note
	try	s_mxcsr, 1f
	movl	$0xffff0000, area(%rip)
	ldmxcsr	area(%rip)
1:	call	note
	title	s_fx
	movl	$0x1f81, area(%rip)
	ldmxcsr	area(%rip)
	fxsave64 area(%rip)
	movl	$0x1f80, area+1024(%rip)
	ldmxcsr	area+1024(%rip)
	fxrstor64 area(%rip)
	stmxcsr	area+1024(%rip)
	mov	area+1024(%rip), %edi
	call	hex
	movzwl	area(%rip), %edi
	call	hex
	call	nl
	call	finish

	.section .rodata
s_tables: .asciz "tables"
s_cr4:	.asciz "cr4"
s_cr4pae: .asciz "cr4, PAE"
s_cr0:	.asciz "cr0"
s_efer:	.asciz "efer"
s_xsetbv0: .asciz "xsetbv"
s_bases: .asciz "bases"
s_wrfs:	.asciz "wrfsbase"
s_xcr:	.asciz "xcr0"
s_xsave: .asciz "xsave"
s_xsavec: .asciz "xsavec"
s_xhead: .asciz "xrstor"
s_mxcsr: .asciz "ldmxcsr"
s_fx:	.asciz "fxsave"
	.bss
	.p2align 6
area:	.skip	4096
