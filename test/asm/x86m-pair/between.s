# Two builds of one program, of our own writing, that leave the same behind and differ in the order in which they wrote it (doc/asm/KERNEL-EMU-SURVEY.md §8, "What a
# judge does not see"). A line that begins with #LETTERS| is in the builds these letters name (bin/repr-asm x86m-check):
#   a, b  the same: two stores between the same two points the other way round, one of them twice
#   c     a store before a fence that a's makes behind it
#   d     a store behind a fence that a's makes before it
#   e     a store before a translation is forgotten
#   f     a fence left out
#   g     a lock left out
#   h     a store where a's exchanges
#   i     a word given 1, a fence, and 2: here 1 and 2 behind the fence
#   j     3, 1, a fence and 2: here 3, the fence, 1 and 2 (told, not judged)
#   k     a store before a model register's write
#   l     a fence before a model register's write, not behind it
#   m     a fence of the loads alone
#   n     the same: a variable of four bytes in the other half of its word
#   o     there, and its store before the fence
# with: lib/pc.s
	.globl	_start, _stext, _etext
	.text
_stext:
	.type	_start, @function
_start:	call	pc_init
	call	publish
	call	twice
	call	last
	cli
	hlt
	nop
	.size	_start, .-_start

	.type	publish, @function
publish:
#c|	movl	$1, ready(%rip)
#acdefghijklmno|	movl	$7, first(%rip)
#acefghijklmno|	movl	$8, second(%rip)
#b|	movl	$8, second(%rip)
#b|	movl	$6, first(%rip)
#b|	movl	$7, first(%rip)
#abcdeghijklno|	mfence
#m|	lfence
#d|	movl	$8, second(%rip)
#abdefghijklmno|	movl	$1, ready(%rip)
#o|	movl	$9, half(%rip)
	sfence
#abcdefghijklmn|	movl	$9, half(%rip)
#e|	movl	$5, table(%rip)
	invlpg	first(%rip)
#abcdfghijklmno|	movl	$5, table(%rip)
#abcdefhijklmno|	lock
	addl	$1, count(%rip)
	mov	$1, %eax
#abcdefgijklmno|	xchg	%eax, owner(%rip)
#h|	mov	%eax, owner(%rip)
	xor	%eax, %eax
	ret
	.size	publish, .-publish

	.type	twice, @function
twice:
#j|	movl	$3, word(%rip)
#abcdefghklmno|	movl	$3, word(%rip)
#abcdefghklmno|	movl	$1, word(%rip)
#i|	nop
	mfence
#ij|	movl	$1, word(%rip)
	movl	$2, word(%rip)
	mfence
	mov	$0xc0000102, %ecx
	mov	$0x5000, %eax
	xor	%edx, %edx
#k|	movl	$4, after(%rip)
#l|	mfence
	wrmsr
#abcdefghijkmno|	mfence
#abcdefghijlmno|	movl	$4, after(%rip)
	mfence
	xor	%eax, %eax
	ret
	.size	twice, .-twice

	.type	last, @function
last:	ret
	.size	last, .-last
_etext:	int3

	.data
	.p2align 3
#no|	.type	other, @object
#no|other:	.long	0
#no|	.size	other, 4
	.type	half, @object
half:	.long	0
	.size	half, 4
#abcdefghijklm|	.type	other, @object
#abcdefghijklm|other:	.long	0
#abcdefghijklm|	.size	other, 4
	.macro	word_ name
	.type	\name, @object
\name:	.quad	0
	.size	\name, 8
	.endm
	word_	first
	word_	second
	word_	ready
	word_	table
	word_	count
	word_	owner
	word_	word
	word_	after
