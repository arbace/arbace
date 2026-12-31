# Two builds of one program, of our own writing, whose code is written in no judged call, and whose stacks are written to from outside (doc/asm/KERNEL-EMU-SURVEY.md
# §8, go/arbace/twin/patch.ae). A line that begins with #LETTERS| is in the builds these letters name (bin/repr-asm x86m-check):
#   a, b  the same; b has its functions and its variables further apart
#   c     two calls in one function, each at the other's place
#   d     two instructions written at one place, in the other order: another one stands there at the end
#   e     a jump on another condition to the same function
#   f     the same jump into the midst of a function, but another function stands there
#   g     the same lea, but another variable stands there
#   h     another number, through a page that still leads there at the end
#   i     another number, by the code's own address
#   j     another number beside the stack, by code that runs on it
#   k     another number where a stack was before, by code on another
#   l     another number into the filling behind a function; in b that one is another function's
# with: lib/pc.s
	.globl	_start, _stext, _etext
	.set	V, 0x2aaaaaaab000
	.set	SMALL, 0x1803000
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
	call	work
	mov	%rsp, %rbx
	mov	$SMALL, %rsp
	call	inner
	mov	%rbx, %rsp
	call	later
	call	rest
	cli
	hlt
	nop
	.size	_start, .-_start

	.type	work, @function
work:	lea	spot+3(%rip), %rax
	mov	%rax, pt+8*(V>>12&511)(%rip)
	movabs	$V, %rdx
	invlpg	(%rdx)
	mfence
#abdefghijkl|	movl	$one-.Lp1-5, .Lp1-spot+1(%rdx)
#c|	movl	$two-.Lp1-5, .Lp1-spot+1(%rdx)
	mfence
#abdefghijkl|	movl	$two-.Lp2-5, .Lp2-spot+1(%rdx)
#c|	movl	$one-.Lp2-5, .Lp2-spot+1(%rdx)
	mfence
#abcefghijkl|	movl	$0x11223344, .Lp3-spot+1(%rdx)
#d|	movl	$0x11223345, .Lp3-spot+1(%rdx)
	mfence
#abcefghijkl|	movl	$0x11223345, .Lp3-spot+1(%rdx)
#d|	movl	$0x11223344, .Lp3-spot+1(%rdx)
	mfence
#abcdfghijkl|	movb	$0x84, .Lp4-spot+1(%rdx)
#e|	movb	$0x85, .Lp4-spot+1(%rdx)
	movl	$one-.Lp4-6, .Lp4-spot+2(%rdx)
	mfence
	movb	$0xe9, .Lp5-spot(%rdx)
	movl	$.Lmidst-.Lp5-5, .Lp5-spot+1(%rdx)
	mfence
#abcdefhijkl|	lea	left(%rip), %rax
#g|	lea	right(%rip), %rax
	lea	.Lp6+7(%rip), %rcx
	sub	%rcx, %rax
	movl	$0x3d8d48, .Lp6-spot(%rdx)
	movl	%eax, .Lp6-spot+3(%rdx)
	mfence
	lea	kept+3(%rip), %rax
	mov	%rax, pt+8*(V>>12&511)(%rip)
	invlpg	(%rdx)
	mfence
#abcdefgijkl|	movl	$0x21222324, 1(%rdx)
#h|	movl	$0x21222325, 1(%rdx)
#abcdefghjkl|	movl	$0x31323334, plain+1(%rip)
#i|	movl	$0x31323335, plain+1(%rip)
#abcdefghijk|	movl	$0x41424344, .Lfill(%rip)
#l|	movl	$0x41424345, .Lfill(%rip)
	mfence
	ret
	.size	work, .-work

	.type	inner, @function
inner:
#abcdefghikl|	movq	$5, SMALL+64
#j|	movq	$7, SMALL+64
	xor	%eax, %eax
	ret
	.size	inner, .-inner

	.type	later, @function
later:
#abcdefghijl|	movq	$5, SMALL-1024
#k|	movq	$7, SMALL-1024
	xor	%eax, %eax
	ret
	.size	later, .-later

	.type	rest, @function
rest:	xor	%eax, %eax
	mfence
	ret
	.size	rest, .-rest

	.p2align 12
	.type	spot, @function
spot:	mov	$1, %eax
.Lp1:	call	.Lp1+5
	nop
.Lp2:	call	.Lp2+5
	nop
.Lp3:	mov	$0, %eax
	nop
.Lp4:	.byte	0x0f, 0x84, 0, 0, 0, 0
	nop
.Lp5:	mov	$0, %eax
	nop
.Lp6:	.byte	0x48, 0xc7, 0xc0, 0, 0, 0, 0
	ret
	.size	spot, .-spot
	.p2align 12
	.type	kept, @function
kept:	mov	$0, %eax
	ret
	.size	kept, .-kept
	.p2align 12
	.type	plain, @function
plain:	mov	$0, %eax
	ret
	.size	plain, .-plain
#acdefghijkl|.Lfill:	.space	16, 0xcc
#b|	.space	192, 0xcc
	.type	one, @function
one:	ret
	.size	one, .-one
#b|	.space	64, 0xcc
#b|.Lfill:	.space	16, 0xcc
	.type	two, @function
two:	ret
	.size	two, .-two
	.p2align 4
#abcdeghijkl|	.type	far, @function
#abcdeghijkl|far:	xor	%eax, %eax
#f|	.type	other, @function
#f|other:	xor	%eax, %eax
.Lmidst:	ret
#abcdeghijkl|	.size	far, .-far
#f|	.size	other, .-other
	.p2align 4
#abcdeghijkl|	.type	other, @function
#abcdeghijkl|other:	xor	%eax, %eax
#f|	.type	far, @function
#f|far:	xor	%eax, %eax
	ret
#abcdeghijkl|	.size	other, .-other
#f|	.size	far, .-far
_etext:	int3

	.data
	.p2align 3
#b|	.space	256
#abcdefhijkl|	.type	left, @object
#abcdefhijkl|left:	.quad	0
#abcdefhijkl|	.size	left, 8
#g|	.type	right, @object
#g|right:	.quad	0
#g|	.size	right, 8
	.type	last, @object
last:	.quad	0
	.size	last, 8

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
