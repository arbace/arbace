# Two builds of one program (doc/asm/KERNEL-EMU-SURVEY.md §8), of our own writing; again.sig says what is compared. bin/repr-asm x86m-check makes the builds:
#   a  search: asks for a name's length once, before it goes through a table; insert: asks later, for its tree is empty, and then for another's
#      layout: calls turn in a loop, and get
#      tick: called where an interrupt cut off a program that had let it in and was about to lower a count; it
#      raises it, and so does tock, which it calls on a stack of its own
#      await: another program, on its own stack, stores into the frame of await's caller, beside what await was given
#      renew: a page is cleared and serves another program as its stack, whose frames leave a word there
#   b  search asks at each entry; insert asks before it looks at the tree; layout has the loop written out and does itself what get
#      does; the count was lowered when the interrupt came; the thing beside lies on
#      the other side; the frames leave their word elsewhere. The same
#   c  b, but search asks at the third entry for another name's length
#   d  b, but the name is a shorter one when search asks the third time
#   e  b, but tick raises the count by one more
#   f  b, but the instruction before the place that was cut off is not the one that lets interrupts in
#   g  b, but the other program stores another number
#   h  b, but await does it itself, on its own stack
#   i  b, but a word is left there by the page's other address, which the frames leave alone in both
#   j  b, but insert asks for the first name's length in the end
# with: lib/pc.s
	.globl	_start, _stext, _etext
	.text
_stext:
	.type	_start, @function
_start:
	call	pc_init
	call	search
	call	insert
	call	layout
	call	cut
	call	give
	call	renew
	call	finish
	.size	_start, .-_start

	.type	strlen, @function
strlen:	xor	%eax, %eax
1:	cmpb	$0, (%rdi,%rax)
	je	2f
	inc	%rax
	jmp	1b
2:	ret
	.size	strlen, .-strlen

	.type	search, @function
search:	push	%rbx
#a|	lea	name(%rip), %rdi
#a|	call	strlen
	mov	$4, %ebx
1:
#bcdefghij|	lea	name(%rip), %rdi
#c|	lea	longer(%rip), %rax
#c|	cmp	$2, %ebx
#c|	cmove	%rax, %rdi
#d|	cmp	$2, %ebx
#d|	jne	3f
#d|	movb	$0, 2(%rdi)
#d|3:
#bcdefghij|	call	strlen
	dec	%ebx
	jnz	1b
	call	mark
	pop	%rbx
	ret
	.size	search, .-search

	.type	mark, @function
mark:	ret
	.size	mark, .-mark

	.type	insert, @function
insert:						# the call stands in both
#bcdefghij|	lea	name(%rip), %rdi
#bcdefghij|	call	strlen
	cmpq	$0, tree(%rip)
	je	1f
	lea	name(%rip), %rdi
	call	strlen
1:	call	mark
	lea	name(%rip), %rdi
	call	strlen
	call	mark
#abcdefghi|	lea	longer(%rip), %rdi
#j|	lea	name(%rip), %rdi
	call	strlen
	ret
	.size	insert, .-insert

	.type	layout, @function
layout:						# turn twice, in a loop or written out, and get once, by its own code or not
	push	%rbx
#a|	call	get
	call	fold
#a|	mov	$2, %ebx
#a|1:	call	turn
#a|	dec	%ebx
#a|	jnz	1b
#bcdefghij|	call	turn
#bcdefghij|	call	turn
	pop	%rbx
	ret
	.size	layout, .-layout

	.type	turn, @function
turn:	call	get
	call	mark
	ret
	.size	turn, .-turn

	.type	fold, @function
fold:	ret
	.size	fold, .-fold

	.type	get, @function
get:	ret
	.size	get, .-get

	.type	cut, @function
cut:	push	%rbp				# what is cut off, as if an interrupt had come at .Lcut
	mov	%rsp, %rbp
	movq	$5, count(%rip)
#bcdefghij|	decq	count(%rip)
	sub	$0x40, %rsp
	mov	%rsp, %rax
	mov	%ss, %ecx			# as the processor pushes it
	push	%rcx
	push	%rax
	pushfq
	mov	%cs, %ecx
	push	%rcx
	lea	.Lcut(%rip), %rcx
	push	%rcx
	mov	$16, %ecx			# and sixteen registers below
2:	pushq	$0
	dec	%ecx
	jnz	2b
	mov	%rsp, %rdi
	call	tick
	mov	%rbp, %rsp
	pop	%rbp
	ret
#abcdeghij|	sti
#f|	nop
#a|	jmp	.Lcut
#a|	nop
#a|.Lcut:
	decq	count(%rip)
#bcdefghij|.Lcut:
	ret
	.size	cut, .-cut

	.type	tick, @function
tick:	addq	$16, count(%rip)
#e|	incq	count(%rip)
	mov	%rsp, %rdx
	mov	$0x6fc000, %esp			# the interrupts' own stack
	push	%rdx
	call	tock
	pop	%rsp
	ret
	.size	tick, .-tick

	.type	tock, @function
tock:	addq	$16, count(%rip)
	ret
	.size	tock, .-tock

	.type	give, @function
give:	sub	$0x98, %rsp			# the thing at 0x40, another beside it, behind it or before it
	mov	%rsp, %rdi
	mov	$19, %ecx
	xor	%eax, %eax
	rep stosq
#a|	lea	0x60(%rsp), %rax
#bcdefghij|	lea	0x10(%rsp), %rax
	movq	$0x9d, (%rax)
	not	%rax				# no word that leads there: only by what is stored are the two the same
	mov	%rax, beside(%rip)
	lea	0x40(%rsp), %rdi
	call	await
	add	$0x98, %rsp
	ret
	.size	give, .-give

	.type	await, @function
await:	mov	beside(%rip), %rax
	not	%rax
	mov	%rsp, %rdx
#abcdefgij|	mov	$0x704000, %esp			# another program's stack
	push	$1
#abcdefhij|	movq	$0x9a, (%rax)
#g|	movq	$0x9b, (%rax)
	lea	8(%rax), %rcx			# and a list that is empty: itself
	mov	%rcx, 8(%rax)
	movl	$1, (%rdi)
	mov	%rdx, %rsp
	ret
	.size	await, .-await

	.type	renew, @function
renew:	movabs	$0xffff89000070c000, %rcx
	movq	$0x1234, 0x70bff0		# what is there before
	movq	$0x1234, 0x70bfe8
	movq	$0x1234, 0x70bfe0
	call	page
	ret
	.size	renew, .-renew

	.type	page, @function
page:	movq	$0, 0x70bff8			# cleared
	movq	$0, 0x70bff0
	movq	$0, 0x70bfe8
	movq	$0, 0x70bfe0
	mov	%cr3, %rax
	mov	(%rax), %rdx
	mov	%rdx, 274*8(%rax)
	mov	%rsp, %rdx
	mov	%rcx, %rsp
	push	$1
#a|	push	$2				# a frame's word at 0x70bff0, or 0x70bfe8
#a|	sub	$8, %rsp
#bcdefghij|	sub	$8, %rsp
#bcdefghij|	push	$2
	mov	%rdx, %rsp
	movq	$0, 274*8(%rax)
	mov	%rax, %cr3
#i|	movq	$7, 0x70bfe0
	ret
	.size	page, .-page
_etext:	int3

	.data
	.p2align 3
	.type	count, @object
count:	.quad	0
	.size	count, .-count
	.type	tree, @object
tree:	.quad	0
	.size	tree, .-tree
	.type	beside, @object
beside:	.quad	0
	.size	beside, .-beside
	.type	name, @object
name:	.asciz	"reed"
	.size	name, .-name
	.type	longer, @object
longer:	.asciz	"reedbank"
	.size	longer, .-longer
