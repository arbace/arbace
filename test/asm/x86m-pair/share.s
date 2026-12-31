# Two builds of one program, of our own writing, whose stack is a variable of 128 bytes with others beside it, first at its own address, then at
# another of the kernel's half (doc/asm/KERNEL-EMU-SURVEY.md §8). A line that begins with #LETTERS| is in the builds these letters name (bin/repr-asm x86m-check):
#   a, b  the same, b with a longer frame
#   c     another variable locked
#   d     a store behind a fence that a's makes before it
#   e     another number stored
# with: lib/pc.s
	.globl	_start, _stext, _etext
	.set	V, 0xfffffe0000000000
	.text
_stext:
	.type	_start, @function
_start:	call	pc_init
	mov	%cr3, %rbx
	lea	pdpt+3(%rip), %rax
	mov	%rax, 8*(V>>39&511)(%rbx)
	lea	pd+3(%rip), %rax
	mov	%rax, pdpt(%rip)
	lea	pt+3(%rip), %rax
	mov	%rax, pd(%rip)
	lea	tiny+3(%rip), %rax
	mov	%rax, pt(%rip)
	mov	%rsp, %rbx
	lea	tiny+128(%rip), %rsp
	call	work
	movabs	$V+128, %rsp
	call	work
	mov	%rbx, %rsp
	cli
	hlt
	nop
	.size	_start, .-_start

	.type	work, @function
work:	sub	$16, %rsp
#b|	sub	$16, %rsp
	movq	$0, (%rsp)
	lock
#abde|	incl	mine(%rip)
#c|	incl	yours(%rip)
#abcd|	mov	$1, %eax
#e|	mov	$2, %eax
#abce|	mov	%eax, word(%rip)
	mfence
#d|	mov	%eax, word(%rip)
	mfence
	xor	%eax, %eax
#b|	add	$16, %rsp
	add	$16, %rsp
	ret
	.size	work, .-work
_etext:	int3

	.data
	.p2align 12
	.type	tiny, @object
tiny:	.space	128
	.size	tiny, 128
	.type	mine, @object
mine:	.quad	0
	.size	mine, 8
	.type	yours, @object
yours:	.quad	0
	.size	yours, 8
	.type	word, @object
word:	.quad	0
	.size	word, 8

	.bss
	.p2align 12
pdpt:	.space	4096
pd:	.space	4096
pt:	.space	4096
