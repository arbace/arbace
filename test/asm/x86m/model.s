# The model registers of the machine check and of the memory's types, as a kernel for many machines asks for them (doc/asm/KERNEL-EMU-SURVEY.md,
# KE8): the lockstep's processor answers each itself.
# with: lib/pc.s
# stdout: "check 0000000000000020 0000000000000000\n"
# stdout: "bank 0 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000\n"
# stdout: "bank 31 0000000000000000 0000000000000000 0000000000000000 0000000000000000 ffffffffffffffff\n"
# stdout: "types 0000000000000508 0000000000000000 0000000000000000 0000000000000c06 00000000fff00800\n"
# stdout: "end\n"
	.globl	_start
	.text
	.macro	title text
	lea	\text(%rip), %rdi
	call	say
	.endm
	.macro	read n
	mov	$\n, %ecx
	rdmsr
	shl	$32, %rdx
	lea	(%rax,%rdx), %rdi
	call	hex
	.endm
	.macro	write n, v
	mov	$\n, %ecx
	mov	$\v, %rax
	mov	%rax, %rdx
	shr	$32, %rdx
	wrmsr
	.endm
_start:
	call	pc_init
	title	s_check
	read	0x179
	read	0x17a
	call	nl
	title	s_bank0
	read	0x400
	read	0x401
	read	0x402
	read	0x403
	write	0x400, 0
	write	0x401, 0
	read	0x400
	call	nl
	title	s_bank31
	read	0x47c
	read	0x47d
	read	0x47e
	read	0x47f
	write	0x47c, -1
	read	0x47c
	call	nl
	title	s_types
	read	0xfe
	read	0x2ff
	read	0x26f
	write	0x2ff, 0xc06
	read	0x2ff
	write	0x2ff, 0
	write	0x201, 0xfff00800
	read	0x201
	call	nl
	jmp	finish
	.section .rodata
s_check:	.asciz	"check"
s_bank0:	.asciz	"bank 0"
s_bank31:	.asciz	"bank 31"
s_types:	.asciz	"types"
