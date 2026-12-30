# Two builds of one program that lay four things elsewhere (doc/asm/KERNEL-EMU-SURVEY.md §8), of our own writing; apart.sig says what is compared.
# bin/repr-asm x86m-check makes the builds:
#   a  handle: given the registers of what an interrupt cut off, it stores to a word further up, in the frame of what was cut off
#      enter: the slot of a table that a hash of an address chooses; what is put there is an address outside the image; tuck, which it calls and
#      which apart.sig doesn't name, does the same with another table
#      poke: given a place one byte into a static call
#      here: given the address where it is called
#   b  each lies elsewhere: the frame is shorter, the address is hashed to another slot, the place is another static call's by the same pointer, an
#      instruction that sets the other argument stands between the address and the call. The same
#   c  b, but handle stores another number
#   d  b, but handle stores nothing
#   e  b, but another address is put into the table
#   h  b, but tuck puts another there
#   f  b, but the place is two bytes into the static call
#   g  b, but an instruction that sets no argument stands there, too
#   i  b, but the address is two bytes further on, inside an instruction
# with: lib/pc.s
	.globl	_start, _stext, _etext
	.text
_stext:
	.type	_start, @function
_start:
	call	pc_init
	call	cut
	call	give
	call	finish
	.size	_start, .-_start

	.type	cut, @function
cut:	push	%rbp				# what is cut off: a word of its frame waits for handle
	mov	%rsp, %rbp
#a|	sub	$0x60, %rsp
#bcdefghi|	sub	$0x40, %rsp
	mov	%rsp, %rax
#a|	lea	0x30(%rsp), %rcx
#bcdefghi|	lea	0x10(%rsp), %rcx
	movq	$0, (%rcx)
	mov	%rcx, waits(%rip)
	mov	%ss, %ecx			# as the processor pushes it
	push	%rcx
	push	%rax
	pushfq
	mov	%cs, %ecx
	push	%rcx
	lea	1f(%rip), %rcx
	push	%rcx
	mov	$16, %ecx			# and sixteen registers below
2:	pushq	$0
	dec	%ecx
	jnz	2b
	mov	%rsp, %rdi
	call	handle
1:	mov	%rbp, %rsp
	pop	%rbp
	ret
	.size	cut, .-cut

	.type	handle, @function
handle:	mov	waits(%rip), %rax
#abefghi|	movl	$2, (%rax)
#c|	movl	$3, (%rax)
	ret
	.size	handle, .-handle

	.type	give, @function
give:	lea	pointer(%rip), %rdi
	call	enter
#a|	lea	.Lone+1(%rip), %rdi
#bcdeghi|	lea	.Ltwo+1(%rip), %rdi
#f|	lea	.Ltwo+2(%rip), %rdi
	call	poke
#bcdefghi|	nop
#abcdefgh|	lea	.Lhere(%rip), %rdi
#i|	lea	.Lhere+2(%rip), %rdi
.Lhere:
#bcdefghi|	mov	$1, %esi
#g|	nop
	call	here
	ret
	.size	give, .-give

	.type	enter, @function
enter:	movabs	$0xffff8880001600c0, %rax
#e|	add	$0x40, %rax
#a|	mov	%rax, table+0x28(%rip)
#bcdefghi|	mov	%rax, table+0x1d00(%rip)
	call	tuck
	ret
	.size	enter, .-enter

	.type	tuck, @function
tuck:	movabs	$0xffff888000000010, %rax	# its lower half is a distance to a place of the image, too
#h|	add	$0x40, %rax
#a|	mov	%rax, shelf+0x1d00(%rip)
#bcdefghi|	mov	%rax, shelf+0x78(%rip)
	ret
	.size	tuck, .-tuck

	.type	poke, @function
poke:	mov	%dil, last(%rip)
	movb	$0, last(%rip)
	ret
	.size	poke, .-poke

	.type	here, @function
here:	mov	%dil, last(%rip)
	movb	$0, last(%rip)
	ret
	.size	here, .-here

	.type	user, @function
user:	nop
.Lone:	.byte	0x0f, 0x1f, 0x44, 0, 0
	ret
	.size	user, .-user
	.type	other, @function
other:
.Ltwo:	.byte	0x0f, 0x1f, 0x44, 0, 0
	ret
	.size	other, .-other
_etext:	int3

	.data
	.p2align 3
	.globl	__start_static_call_sites, __stop_static_call_sites
__start_static_call_sites:			# the place, its pointer
	.long	.Lone-., pointer-.
	.long	.Ltwo-., pointer-.
__stop_static_call_sites:
	.quad	0
	.type	pointer, @object
pointer: .quad	user
	.size	pointer, .-pointer
	.type	waits, @object
waits:	.quad	0
	.size	waits, .-waits
	.type	last, @object
last:	.quad	0
	.size	last, .-last
	.bss
	.p2align 4
	.type	table, @object
table:	.skip	8192
	.size	table, .-table
	.type	shelf, @object
shelf:	.skip	8192
	.size	shelf, .-shelf
