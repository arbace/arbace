# Two builds of one program, of our own writing, for `x86m compare --units` (doc/asm/KERNEL-EMU-SURVEY.md, KE4): of what is done between a table's two marks, at the places that a
# program writes into its own code, and in a function that never returns. told.units says which function is of which unit. A line that begins with #LETTERS| is in the builds these
# letters name (bin/repr-asm x86m-check):
#   a  the one; b  the other, whose code lies elsewhere, so its table has other bytes, which lead to the same functions in the same order: the walk is followed. The two are the same
#   c  b, but the first function of the table counts by another number
#   d  b, but the jump that a key is for is never written
#   e  b, but the pointer of the static call is never given its function
#   f  b, but the table holds its functions the other way round: the walk is passed over, with what is done in it
#   g  b, but the function that never returns leaves another number: it is entered, and not judged
#   h  b, but a call is not made that stands in the code of its caller there, too
#   i  b, but a function without arguments, which is entered while a register still holds the place of the static call, counts by another number
# with: lib/pc.s
	.globl	_start, _stext, _etext
	.text
_stext:
	.type	_start, @function
_start:	call	pc_init
	lea	__start_steps(%rip), %rdi
	lea	__stop_steps(%rip), %rsi
	call	steps
#abcefghi|	lea	__start___jump_table(%rip), %rdi
#abcefghi|	mov	$1, %esi
#abcefghi|	call	turn
#abcdfghi|	lea	.Lgate(%rip), %rdi
#abcdfghi|	lea	goal(%rip), %rsi
#abcdfghi|	call	give
	call	plain
	call	perhaps
	call	last
	.size	_start, .-_start
#bcdefghi|	.skip	48, 0x90
	.type	steps, @function
steps:	push	%rbx
	push	%rbp
	mov	%rdi, %rbx
	mov	%rsi, %rbp
1:	cmp	%rbp, %rbx
	jae	2f
	call	*(%rbx)
	add	$8, %rbx
	jmp	1b
2:	pop	%rbp
	pop	%rbx
	ret
	.size	steps, .-steps
	.type	alpha, @function
alpha:
#abdefghi|	mov	$3, %edi
#c|	mov	$4, %edi
	call	count
	ret
	.size	alpha, .-alpha
	.type	beta, @function
beta:	mov	$5, %edi
	call	count
	ret
	.size	beta, .-beta
	.type	count, @function
count:	add	%edi, total(%rip)
	ret
	.size	count, .-count
	.type	turn, @function
turn:	movslq	(%rdi), %rax
	movb	$0xe9, (%rdi,%rax)
	ret
	.size	turn, .-turn
	.type	give, @function
give:	incl	given(%rip)
	ret
	.size	give, .-give
	.type	goal, @function
goal:	ret
	.size	goal, .-goal
	.type	plain, @function
plain:
#abcdefgh|	mov	$8, %eax
#i|	mov	$9, %eax
	add	%eax, given+4(%rip)
	ret
	.size	plain, .-plain
	.type	perhaps, @function
perhaps: cmpl	$0, given+4(%rip)
#abcdefgi|	je	1f
#h|	jne	1f
	call	note
1:	ret
	.size	perhaps, .-perhaps
	.type	note, @function
note:	incl	total+4(%rip)
	ret
	.size	note, .-note
	.type	last, @function
last:
#abcdefhi|	movl	$6, total+4(%rip)
#g|	movl	$7, total+4(%rip)
	call	finish
	.size	last, .-last
	.type	gates, @function
gates:	nop				# a place of a jump where a function begins is that function, too
.Ljump:	.byte	0x0f, 0x1f, 0x44, 0, 0
#bcdefghi|.Lmore:	.byte	0x0f, 0x1f, 0x44, 0, 0
.Lgate:	.byte	0x0f, 0x1f, 0x44, 0, 0
#bcdefghi|.Lwide:	.byte	0x0f, 0x1f, 0x44, 0, 0
.Lout:	ret
	.size	gates, .-gates
_etext:	int3
	.data
	.p2align 3
	.globl	__start_steps, __stop_steps
__start_steps:
#abcdeghi|	.quad	alpha, beta
#f|	.quad	beta, alpha
__stop_steps:
	.quad	0
	.globl	__start___jump_table, __stop___jump_table
__start___jump_table:				# the place, where it jumps, its key
	.long	.Ljump-., .Lout-.
	.quad	key-.
#bcdefghi|	.long	.Lmore-., .Lout-.
#bcdefghi|	.quad	key-.
__stop___jump_table:
	.quad	0
	.globl	__start_static_call_sites, __stop_static_call_sites
__start_static_call_sites:			# the place, its pointer
	.long	.Lgate-., pointer-.
#bcdefghi|	.long	.Lwide-., pointer-.
__stop_static_call_sites:
	.quad	0
	.type	key, @object
key:	.quad	0
	.size	key, .-key
	.type	pointer, @object
pointer: .quad	goal
	.size	pointer, .-pointer
	.type	total, @object
total:	.quad	0
	.size	total, .-total
	.type	given, @object
given:	.quad	0
	.size	given, .-given
