# Two builds of one program that hands two things in its frame to a function (doc/asm/KERNEL-EMU-SURVEY.md §8), of our own writing; leads.sig says what is
# compared. In one build a word that an earlier use of the frame left leads to the place that the function stores to, so that the place has another name
# there, and what is stored, an address, is another number in each image. bin/repr-asm x86m-check makes the builds:
#   a  no such word
#   b  the word beside the first thing leads into the second. The same
#   c  b, but the address of another variable is stored
# with: lib/pc.s
	.globl	_start
	.text
	.type	_start, @function
_start:
	call	pc_init
	call	give
	call	finish
	.size	_start, .-_start

	.type	give, @function
give:	sub	$0x58, %rsp
	movq	$0, 0x00(%rsp)			# the first thing, 32 bytes
	movq	$0, 0x08(%rsp)
	movq	$0, 0x10(%rsp)
	movq	$0, 0x18(%rsp)
	movq	$0, 0x20(%rsp)
	movq	$0, 0x28(%rsp)			# what lies between the two
#bc|	lea	0x38(%rsp), %rax
#bc|	mov	%rax, 0x28(%rsp)
	movq	$0, 0x30(%rsp)			# the second
	movq	$0, 0x38(%rsp)
	movq	$0, 0x40(%rsp)
	movq	$0, 0x48(%rsp)
	mov	%rsp, %rdi
	lea	0x30(%rsp), %rsi
	call	fill
	add	$0x58, %rsp
	ret
	.size	give, .-give

	.type	fill, @function
fill:
#ab|	lea	thing(%rip), %rax
#c|	lea	other(%rip), %rax
	mov	%rax, 8(%rsi)
	movq	$32, 16(%rsi)
	ret
	.size	fill, .-fill

	.data
	.p2align 3
#bc|	.quad	1, 2, 3, 4, 5
	.type	thing, @object
thing:	.quad	0
	.size	thing, .-thing
	.type	other, @object
other:	.quad	0
	.size	other, .-other
