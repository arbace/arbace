# Two builds of one program that compares two strings and sorts a table of its own addresses (doc/asm/KERNEL-EMU-SURVEY.md §8), of our own writing; order.sig
# says what is compared. How large strcmp's result is, and in what order the entries stood before the sort, is each build's own. bin/repr-asm x86m-check makes:
#   a  the one
#   b  the other: strcmp's result is eight times a's, the code is longer, the entries stand otherwise at first. The same
#   c  b, but the result is of the other sign
#   d  b, but the function that says which of two entries is the later one says it of two of them wrongly
#   e  b, but an entry of the table leads to the first thing, not the third
#   f  b, but the sort changes an entry, in a part that says nothing of its thing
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
arrange:					# the entries (rdi, esi of them, edx bytes each) by the address of their thing
	push	%rbx
	push	%rbp
	push	%r12
	mov	%rdi, %rbx
	lea	-1(%rsi), %ebp
1:	test	%ebp, %ebp
	je	4f
	xor	%r12d, %r12d
2:	mov	%r12, %rdi
	shl	$4, %rdi
	add	%rbx, %rdi
	call	later
	test	%eax, %eax
	je	3f
	mov	%r12, %rdi
	shl	$4, %rdi
	add	%rbx, %rdi
	call	turn
3:	inc	%r12
	cmp	%rbp, %r12
	jb	2b
	dec	%ebp
	jmp	1b
4:
#g|	movq	$1, beside(%rip)
	pop	%r12
	pop	%rbp
	pop	%rbx
	ret
	.size	arrange, .-arrange

	.type	later, @function
later:	mov	8(%rdi), %rcx
#d|	lea	8(%rdi,%rcx), %rax
#d|	lea	third(%rip), %rdx
#d|	cmp	%rdx, %rax
#d|	je	1f
	mov	24(%rdi), %rdx
	add	$16, %rdx
	xor	%eax, %eax
	cmp	%rdx, %rcx
	setg	%al
	ret
#d|1:	xor	%eax, %eax
#d|	ret
	.size	later, .-later

	.type	turn, @function
turn:	mov	(%rdi), %eax			# each distance is from where it stands
	mov	4(%rdi), %ecx
	mov	8(%rdi), %rdx
	mov	16(%rdi), %r8d
	mov	20(%rdi), %r9d
	mov	24(%rdi), %r10
	add	$16, %r8d
	add	$16, %r9d
	add	$16, %r10
	sub	$16, %eax
	sub	$16, %ecx
	sub	$16, %rdx
	mov	%r8d, (%rdi)
	mov	%r9d, 4(%rdi)
	mov	%r10, 8(%rdi)
	mov	%eax, 16(%rdi)
#f|	inc	%ecx
	mov	%ecx, 20(%rdi)
	mov	%rdx, 24(%rdi)
	ret
	.size	turn, .-turn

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
