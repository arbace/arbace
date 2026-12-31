# Two builds of one program, of our own writing, that leave something where the judge doesn't look when a call is over (doc/asm/KERNEL-EMU-SURVEY.md §8). A line
# that begins with #LETTERS| is in the builds these letters name (bin/repr-asm x86m-check):
#   a, b  the same: a call and a number put into the code through a page that leads there for a moment; b has its functions further apart
#   c     another number put into the code so
#   d     a call of another function put there, by the same distance
#   e     one address of a stack stored for another, before a fence and not behind it
#   f     an address of a string without a name, likewise
#   g     a store of four bytes, not of eight, into memory that was a stack before
# with: lib/pc.s
	.globl	_start, _stext, _etext
	.set	V, 0x2aaaaaaab000
	.set	OLD, 0x1804000
	.text
_stext:
	.type	_start, @function
_start:	call	pc_init
	mov	%cr3, %rbx
	lea	pdpt+3(%rip), %rax
	mov	%rax, 8*(V>>39&511)(%rbx)
	lea	pd+3(%rip), %rax
	mov	%rax, pdpt+8*(V>>30&511)(%rip)
	lea	pt+3(%rip), %rax
	mov	%rax, pd+8*(V>>21&511)(%rip)
	call	poke
	call	site
	lea	-256(%rsp), %rax
	mov	%rax, top(%rip)
	lea	.Lone(%rip), %rax
	mov	%rax, text(%rip)
	mfence
	call	publish
	mov	%rsp, %rbx
	mov	$OLD, %rsp
	call	idle
	mov	%rbx, %rsp
	call	reuse
	cli
	hlt
	nop
	.size	_start, .-_start

	.type	poke, @function
poke:	lea	site(%rip), %rcx
	mov	%rcx, %rax
	and	$-4096, %rax
	or	$3, %rax
	mov	%rax, pt+8*(V>>12&511)(%rip)
	movabs	$V, %rdx
	and	$4095, %ecx
	add	%rcx, %rdx
	invlpg	(%rdx)
	mfence
#abcefg|	movl	$two-one, %eax
#d|	movl	$three-one, %eax
	addl	one_at(%rip), %eax
	movl	%eax, 1(%rdx)
	mfence
	movb	$0xe8, (%rdx)
#abdefg|	movl	$0x11223344, 6(%rdx)
#c|	movl	$0x11223345, 6(%rdx)
	movq	$0, pt+8*(V>>12&511)(%rip)
	mfence
	invlpg	(%rdx)
	xor	%eax, %eax
	xor	%edx, %edx
	xor	%ecx, %ecx
	ret
	.size	poke, .-poke

	.type	publish, @function
publish:
	lea	-512(%rsp), %rax
	lea	.Ltwo(%rip), %rdx
#e|	mov	%rax, top(%rip)
#f|	mov	%rdx, text(%rip)
	mfence
#abcdfg|	mov	%rax, top(%rip)
#abcdeg|	mov	%rdx, text(%rip)
	mfence
	xor	%eax, %eax
	ret
	.size	publish, .-publish

	.type	idle, @function
idle:	push	%rbx
	pop	%rbx
	xor	%eax, %eax
	ret
	.size	idle, .-idle

	.type	reuse, @function
reuse:
#abcdef|	movq	$1, OLD-256
#g|	movl	$1, OLD-256
	xor	%eax, %eax
	ret
	.size	reuse, .-reuse

	.p2align 6
	.type	site, @function
site:	.byte	0xe9			# a jump over the distance, until the call is there whole
	.long	one-(.+4)
	test	$0, %eax
	ret
	.size	site, .-site
#b|	.space	192, 0xcc
	.type	one, @function
one:	ret
	.size	one, .-one
	.p2align 4
	.type	two, @function
two:	ret
	.size	two, .-two
	.p2align 4
	.type	three, @function
three:	ret
	.size	three, .-three
_etext:	int3

	.section .rodata.str,"aMS",@progbits,1
.Lone:	.string	"one"
.Ltwo:	.string	"another"

	.data
	.p2align 3
	.type	one_at, @object
one_at:	.quad	one-site-5
	.size	one_at, 8
	.type	top, @object
top:	.quad	0
	.size	top, 8
	.type	text, @object
text:	.quad	0
	.size	text, 8

	.bss
	.p2align 12
	.macro	page name
	.type	\name, @object
\name:	.space	4096
	.size	\name, 4096
	.endm
	page	pdpt
	page	pd
	page	pt
