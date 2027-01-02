# Two builds of one program that compares two strings and sorts a table of its own addresses (doc/asm/KERNEL-EMU-SURVEY.md §8), of our own writing; order.sig
# says what is compared. How large strcmp's result is, and in what order the entries stood before the sort, is each build's own. bin/repr-asm x86m-check makes:
#   a  the one
#   b  the other: strcmp's result is eight times a's, the code is longer, the entries stand otherwise at first. The same
#   c  b, but the result is of the other sign
#   d  b, but the function that says which of two entries is the later one says it of two of them wrongly
#   e  b, but an entry of the table leads to the first thing, not the third
#   f  b, but the sort changes the entries, in a part that says nothing of their things
#   g  b, but it stores beside the table as well
# with: lib/pc.s
	.globl	_start
	.text
	.type	_start, @function
_start:
	call	pc_init
	call	weigh
	lea	__start___jump_table(%rip), %rdi
	mov	$(__stop___jump_table-__start___jump_table)/16, %esi
	mov	$16, %edx
	call	arrange
	call	finish
	.size	_start, .-_start

#bcdefg|	.fill	40, 1, 0x90
	.type	weigh, @function
weigh:	lea	short(%rip), %rdi
	lea	long(%rip), %rsi
	call	strcmp
	ret
	.size	weigh, .-weigh

	.type	strcmp, @function
strcmp:	movzbl	(%rdi), %eax
	movzbl	(%rsi), %ecx
	inc	%rdi
	inc	%rsi
	test	%eax, %eax
	je	.Lend
	cmp	%ecx, %eax
	je	.Lnext
.Lend:
#abdefg|	sub	%ecx, %eax
#c|	sub	%eax, %ecx
#c|	mov	%ecx, %eax
#bcdefg|	shl	$3, %eax			# how large it is is each one's own
	ret
.Lnext:	jmp	.Lmore
.Lmore:	movzbl	(%rdi), %eax
	movzbl	(%rsi), %ecx
	inc	%rdi
	inc	%rsi
	test	%eax, %eax
	je	.Lend
	cmp	%ecx, %eax
	je	.Lnext
	jmp	.Lend
	.size	strcmp, .-strcmp

	.type	arrange, @function
arrange:					# the entries (rdi, esi of them, 16 bytes each) by the address of their thing, by counting: how many belong before each
	push	%rbp
	mov	%rsp, %rbp
	push	%rbx
	push	%r12
	push	%r13
	push	%r14
	mov	%rdi, %rbx
	mov	%esi, %r12d
	mov	%r12d, %eax
	shl	$4, %eax
	sub	%rax, %rsp			# a second table, and below it a number for each entry
	mov	%rsp, %r8
	lea	(,%r12,8), %eax
	add	$15, %eax
	and	$-16, %eax
	sub	%rax, %rsp
	mov	%rsp, %r9
	xor	%eax, %eax
1:	movq	$0, (%r9,%rax,8)
	inc	%eax
	cmp	%r12d, %eax
	jb	1b
	xor	%r13d, %r13d
2:	lea	1(%r13), %r14d			# each two of them are asked once: the one that belongs behind the other counts one more
3:	cmp	%r12d, %r14d
	jae	5f
	mov	%r13, %rdi
	shl	$4, %rdi
	add	%rbx, %rdi
	mov	%r14, %rsi
	shl	$4, %rsi
	add	%rbx, %rsi
	call	later
	test	%eax, %eax
	je	4f
	incq	(%r9,%r13,8)
	inc	%r14d
	jmp	3b
4:	incq	(%r9,%r14,8)			# of two that lead to one thing the second
	inc	%r14d
	jmp	3b
5:	inc	%r13d
	cmp	%r12d, %r13d
	jb	2b
	xor	%r13d, %r13d
6:	mov	%r13, %rdi			# each written once, to its place in the second table
	shl	$4, %rdi
	mov	(%r9,%r13,8), %rdx
	shl	$4, %rdx
	lea	(%r8,%rdx), %rsi
	sub	%rdi, %rdx
	add	%rbx, %rdi
	call	seat
	inc	%r13d
	cmp	%r12d, %r13d
	jb	6b
	lea	(%r12,%r12), %ecx		# and that is the table then
	mov	%r8, %rsi
	mov	%rbx, %rdi
	rep movsq
#g|	movq	$1, beside(%rip)
	lea	-32(%rbp), %rsp
	pop	%r14
	pop	%r13
	pop	%r12
	pop	%rbx
	pop	%rbp
	ret
	.size	arrange, .-arrange

	.type	later, @function
later:						# whether the thing of the entry %rdi lies behind that of the entry %rsi
	mov	8(%rdi), %rax
	lea	8(%rdi,%rax), %rax
	mov	8(%rsi), %rcx
	lea	8(%rsi,%rcx), %rcx
#d|	lea	third(%rip), %rdx		# the third thing before all others
#d|	xor	%r10d, %r10d
#d|	cmp	%rdx, %rax
#d|	cmove	%r10, %rax
#d|	cmp	%rdx, %rcx
#d|	cmove	%r10, %rcx
	cmp	%rcx, %rax
	seta	%al
	movzbl	%al, %eax
	ret
	.size	later, .-later

	.type	seat, @function
seat:						# the entry %rdi written to %rsi, for a place in the table %rdx bytes further: so much less far from all it leads to
	mov	(%rdi), %eax
	sub	%edx, %eax
	mov	%eax, (%rsi)
	mov	4(%rdi), %eax
	sub	%edx, %eax
#f|	inc	%eax
	mov	%eax, 4(%rsi)
	mov	8(%rdi), %rax
	sub	%rdx, %rax
	mov	%rax, 8(%rsi)
	ret
	.size	seat, .-seat

	.type	rare, @function
rare:	ret
	.size	rare, .-rare

	.data
	.globl	__start___jump_table, __stop___jump_table, first, second, third, fourth, short, long
	.p2align 3
	.macro	entry thing
	.long	rare-.
	.long	later-.
	.quad	\thing-.
	.endm
__start___jump_table:
#a|	entry	second
#a|	entry	fourth
#a|	entry	first
#a|	entry	third
#bcdefg|	entry	first
#bcdfg|	entry	third
#e|	entry	first
#bcdefg|	entry	second
#bcdefg|	entry	fourth
__stop___jump_table:
	.quad	0
#bcdefg|	.quad	1, 2, 3
	.type	beside, @object
beside:	.quad	0
	.size	beside, .-beside
	.type	first, @object
first:	.quad	1
	.size	first, .-first
	.type	second, @object
second:	.quad	2
	.size	second, .-second
	.type	third, @object
third:	.quad	3
	.size	third, .-third
	.type	fourth, @object
fourth:	.quad	4
	.size	fourth, .-fourth
	.type	short, @object
short:	.asciz	"measured"
	.size	short, .-short
	.type	long, @object
long:	.asciz	"measurement"
	.size	long, .-long
