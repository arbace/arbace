# Two builds of one program (doc/asm/KERNEL-EMU-SURVEY.md §8), of our own writing, of which one's compiler takes variables apart and calls the parts
# NAME.0 and NAME.1 after the source's name alone, and gives every string a symbol; parts.sig says what is compared. bin/repr-asm x86m-check makes the builds:
#   a  settle: stores 0 into a variable that is 1 from the start; leave: stores nothing; pair: fills the two words of a variable;
#      tell: is given an empty string, the end of another; count: raises a number of the function's own, beside another function's of the same name
#   b  the variable has a flag for it, 0 from the start and then 1; the two words are two variables; the strings have names (_Lc2r_str_1: the check writes
#      the dot of a compiler's own label, which an assembler would leave out). The same
#   c  b, but leave stores into the flag
#   d  b, but pair fills the second word with the first's
#   e  b, but tell is given a string that isn't empty
#   f  b, but count raises its number by two
#   g  b, but settle stores 2, which no flag is
#   h  b, but settle stores nothing
# with: lib/pc.s
	.globl	_start
	.text
	.type	_start, @function
_start:
	call	pc_init
	call	leave
	call	settle
	mov	$5, %edi
	mov	$6, %esi
	call	pair
#a|	lea	1f(%rip), %rdi
#bcdfgh|	lea	_Lc2r_str_1(%rip), %rdi
#e|	lea	_Lc2r_str_2(%rip), %rdi
	call	tell
	call	count
	call	other
	call	finish
	.size	_start, .-_start

	.type	leave, @function
leave:
#c|	movb	$1, early.0(%rip)
	ret
	.size	leave, .-leave

	.type	settle, @function
settle:
#a|	movl	$0, early(%rip)
#bcdef|	movb	$1, early.0(%rip)
#g|	movb	$2, early.0(%rip)
	ret
	.size	settle, .-settle

	.type	pair, @function
pair:
#a|	mov	%rdi, both(%rip)
#a|	mov	%rsi, both+8(%rip)
#bcdefgh|	mov	%rdi, both.0(%rip)
#bcefgh|	mov	%rsi, both.1(%rip)
#d|	mov	%rdi, both.1(%rip)
	ret
	.size	pair, .-pair

	.type	tell, @function
tell:	mov	(%rdi), %al
	ret
	.size	tell, .-tell

	.type	count, @function
count:	incl	own.3(%rip)
#f|	incl	own.3(%rip)
	ret
	.size	count, .-count

	.type	other, @function
other:	incl	own.4(%rip)
	ret
	.size	other, .-other

	.section .rodata
#a|	.ascii	"x"
#a|1:	.byte	0
#bcdefgh|	.type	_Lc2r_str_1, @object
#bcdefgh|_Lc2r_str_1: .byte	0
#bcdefgh|	.size	_Lc2r_str_1, 1
#bcdefgh|	.type	_Lc2r_str_2, @object
#bcdefgh|_Lc2r_str_2: .asciz	"y"
#bcdefgh|	.size	_Lc2r_str_2, 2

	.data
	.p2align 3
#a|	.type	early, @object
#a|early:	.long	1
#a|	.size	early, 4
#bcdefgh|	.type	early.0, @object
#bcdefgh|early.0:	.byte	0
#bcdefgh|	.size	early.0, 1

	.bss
	.p2align 3
#a|	.type	both, @object
#a|both:	.skip	16
#a|	.size	both, 16
#bcdefgh|	.type	both.0, @object
#bcdefgh|both.0:	.skip	8
#bcdefgh|	.size	both.0, 8
#bcdefgh|	.type	both.1, @object
#bcdefgh|both.1:	.skip	8
#bcdefgh|	.size	both.1, 8
	.type	own.3, @object
own.3:	.skip	4
	.size	own.3, 4
	.type	own.4, @object
own.4:	.skip	4
	.size	own.4, 4
