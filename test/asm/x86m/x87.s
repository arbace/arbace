# The x87 as a kernel and its programs meet it (doc/asm/KERNEL-EMU-SURVEY.md, KE8): long doubles with their precision, rounding and flags, the
# faults that leave the stack as it was, a pending exception, its state stored and restored; and palignr. The arithmetic itself is held to
# the processor by `x86m x87`.
# with: lib/pc.s
# stdout: "third aaaaaaaaaaaaaaab 0000000000003ffd 0000000000000220\n"
# stdout: "third, 53 bits aaaaaaaaaaaaa800 0000000000003ffd 0000000000000020\n"
# stdout: "third, 24 bits, up aaaaab0000000000 0000000000003ffd 0000000000000220\n"
# stdout: "whole 0000000000000002 0000000000000002 0000000000000003 fffffffffffffffe\n"
# stdout: "too large 8000000000000000 0000000000000001\n"
# stdout: "sum 0000000000000000 000000000000000b\n"
# stdout: "empty c000000000000000 000000000000ffff 0000000000000041\n"
# stdout: "ts 0000000000000007 0000000000000000\n"
# stdout: "em 0000000000000007 0000000000000000\n"
# stdout: "fstp 000000000000000e 0000000000000002 0000000100000000\n"
# stdout: "kept 0000000000003800 8000000000000000 0000000000003fff\n"
# stdout: "pending 0000000000000010 0000000000000000\n"
# stdout: "cleared 0000000000000000\n"
# stdout: "environment 00000000ffff037f 00000000ffff3000 00000000ffff4fff\n"
# stdout: "image 000000000000037f 0000000000003000 00000000000000c0 8000000000000000 0000000000004000\n"
# stdout: "init 000000000000037f 0000000000000000 0000000000000000\n"
# stdout: "palignr 0c0b0a0908070605 14131211100f0e0d 1f1e1d1c1b1a1918 0000000000000000 0000000000000000\n"
# stdout: "end\n"
	.globl	_start
	.text
	.macro	title text
	lea	\text(%rip), %rdi
	call	say
	.endm
	.macro	try text, at
	lea	\at(%rip), %rax
	mov	%rax, resume(%rip)
	title	\text
	.endm
	.macro	show at
	mov	\at(%rip), %rdi
	call	hex
	.endm
_start:
	call	pc_init
	mov	%cr4, %rax
	or	$0x600, %eax
	mov	%rax, %cr4
	mov	%cr0, %rax
	or	$0x22, %eax			# the numeric error as an exception, wait's too
	mov	%rax, %cr0

	title	s_third
	movw	$0x37f, control(%rip)
	call	third
	title	s_third53
	movw	$0x27f, control(%rip)
	call	third
	title	s_third24
	movw	$0x87f, control(%rip)
	call	third

	title	s_whole				# two and a half: to the even one, down, up; less it: towards 0
	movw	$0x37f, control(%rip)
	call	half
	movw	$0x77f, control(%rip)
	call	half
	movw	$0xb7f, control(%rip)
	call	half
	fninit
	flds	mhalf(%rip)
	fisttpll place(%rip)
	show	place
	call	nl

	title	s_large
	fninit
	fildll	least(%rip)
	fchs
	fistpll	place(%rip)
	show	place
	call	status
	call	nl

	title	s_sum				# 100 numbers of 32 bits, added and taken away
	fninit
	fldz
	mov	$100, %ecx
1:	mov	%ecx, word(%rip)
	fiaddl	word(%rip)
	fld	%st(0)
	fsubrp	%st, %st(1)
	fiaddl	word(%rip)
	fisubl	word(%rip)
	loop	1b
	fistpll	place(%rip)
	show	place
	flds	mhalf(%rip)
	fldz
	fcomip	%st(1), %st			# 0 above it
	seta	%al
	movzbl	%al, %edi
	fstp	%st(0)
	fldz
	fxam
	fnstsw	%ax
	shr	$11, %eax			# C3 of a zero, the top 7
	and	$8, %eax
	lea	2(%rdi,%rax), %edi
	call	hex
	call	nl

	title	s_empty
	fninit
	fstpt	place(%rip)
	show	place
	movzwl	place+8(%rip), %edi
	call	hex
	fnstsw	%ax
	movzbl	%al, %edi
	call	hex
	call	nl

	fninit
	try	s_ts, 1f
	mov	%cr0, %rax
	or	$8, %eax
	mov	%rax, %cr0
	fld1
1:	call	note
	clts
	try	s_em, 1f
	mov	%cr0, %rax
	or	$4, %eax
	mov	%rax, %cr0
	fld1
1:	call	note
	mov	%cr0, %rax
	and	$~4, %eax
	mov	%rax, %cr0

	fld1
	mov	$0x100000000, %rbx		# past what is mapped
	try	s_fstp, 1f
	fstpt	(%rbx)
1:	call	note
	title	s_kept
	call	top
	fstpt	place(%rip)
	show	place
	movzwl	place+8(%rip), %edi
	call	hex
	call	nl

	fxsave	area(%rip)			# a zero division that no mask holds back, restored
	movw	$0x37b, area(%rip)
	movw	$0x8084, area+2(%rip)
	fxrstor	area(%rip)
	try	s_pending, 1f
	fwait
1:	call	note
	title	s_cleared
	fnclex
	fnstsw	%ax
	movzwl	%ax, %edi
	call	hex
	call	nl

	fninit
	title	s_env
	fldz
	fld1
	fadd	%st, %st(0)
	fnstenv	area(%rip)
	fldcw	three(%rip)			# which masks every exception, as now
	movl	area(%rip), %edi
	call	hex
	movl	area+4(%rip), %edi
	call	hex
	movl	area+8(%rip), %edi
	call	hex
	call	nl
	fldenv	area(%rip)
	fxsave	area(%rip)
	title	s_image
	movzwl	area(%rip), %edi
	call	hex
	movzwl	area+2(%rip), %edi
	call	hex
	movzwl	area+4(%rip), %edi
	call	hex
	show	area+32
	movzwl	area+40(%rip), %edi
	call	hex
	call	nl
	fninit
	fxsave	area(%rip)
	title	s_init
	movzwl	area(%rip), %edi
	call	hex
	movzwl	area+2(%rip), %edi
	call	hex
	movzwl	area+4(%rip), %edi
	call	hex
	call	nl

	title	s_palignr
	movdqa	low(%rip), %xmm1
	movdqa	high(%rip), %xmm0
	palignr	$5, %xmm1, %xmm0
	movdqa	%xmm0, area(%rip)
	show	area
	show	area+8
	movdqa	high(%rip), %xmm0
	palignr	$24, low(%rip), %xmm0
	movdqa	%xmm0, area(%rip)
	sub	$8, %rsp
	add	$8, %rsp
	show	area
	show	area+8
	movdqa	high(%rip), %xmm0
	palignr	$32, %xmm1, %xmm0
	movq	%xmm0, %rdi
	call	hex
	call	nl
	jmp	finish

third:						# 1/3 under `control`: its bits, the status without the top
	fninit
	fldcw	control(%rip)
	fld1
	fildl	three(%rip)
	fdivrp	%st, %st(1)
	fstpt	place(%rip)
	fninit
	fldcw	control(%rip)
	fld1
	fildl	three(%rip)
	fdivrp	%st, %st(1)
	fnstsw	%ax
	push	%rax
	show	place
	movzwl	place+8(%rip), %edi
	call	hex
	pop	%rax
	and	$~0x3800, %eax
	movzwl	%ax, %edi
	call	hex
	jmp	nl
half:
	fninit
	fldcw	control(%rip)
	flds	mhalf(%rip)
	fchs
	fistpl	word(%rip)
	mov	word(%rip), %edi
	jmp	hex
status:
	fnstsw	%ax
	movzbl	%al, %edi
	jmp	hex
top:
	fnstsw	%ax
	and	$0x3800, %eax
	mov	%eax, %edi
	jmp	hex

	.section .rodata
s_third:	.asciz	"third"
s_third53:	.asciz	"third, 53 bits"
s_third24:	.asciz	"third, 24 bits, up"
s_whole:	.asciz	"whole"
s_large:	.asciz	"too large"
s_sum:		.asciz	"sum"
s_empty:	.asciz	"empty"
s_ts:		.asciz	"ts"
s_em:		.asciz	"em"
s_fstp:		.asciz	"fstp"
s_kept:		.asciz	"kept"
s_pending:	.asciz	"pending"
s_cleared:	.asciz	"cleared"
s_env:		.asciz	"environment"
s_image:	.asciz	"image"
s_init:		.asciz	"init"
s_palignr:	.asciz	"palignr"
	.p2align 4
low:	.byte	0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15
high:	.byte	16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31
least:	.quad	0x8000000000000000
three:	.long	3
mhalf:	.float	-2.5

	.data
	.p2align 4
area:	.fill	512, 1, 0
place:	.fill	16, 1, 0
word:	.long	0
control: .long	0
