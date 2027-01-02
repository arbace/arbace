# Two builds of one program that counts what it does for each place of a static call (doc/asm/KERNEL-EMU-SURVEY.md §8), of our own
# writing; places.sig says what is compared. One build has more such places. bin/repr-asm x86m-check makes the builds:
#   a  three places, and the trampoline: the number is raised three times for each, by 12
#   b  one place, and the trampoline: by 6. The same
#   c  b, but the number is raised once more at the end
#   d  b, but it is raised four times for each, by 8
#   e  b, but before more, which raises it by one behind all that, another raises it by one: more leaves one too many
# with: lib/pc.s
	.globl	_start, _stext, _etext
	.text
_stext:
	.type	_start, @function
_start:
	call	pc_init
	call	mend
#e|	incq	count(%rip)
	call	more
	call	finish
	.size	_start, .-_start

	.type	user, @function
user:
.Lone:	.byte	0x0f, 0x1f, 0x44, 0, 0
#a|.Ltwo:	.byte	0x0f, 0x1f, 0x44, 0, 0
#a|.Lthree:	.byte	0x0f, 0x1f, 0x44, 0, 0
	ret
	.size	user, .-user

	.type	mend, @function
mend:	push	%rbx				# each place is given the function, the last one first
	lea	__stop_static_call_sites(%rip), %rbx
	jmp	2f
1:	movslq	(%rbx), %rdi
	add	%rbx, %rdi
	lea	user(%rip), %rsi
	call	put
2:	sub	$8, %rbx
	lea	__start_static_call_sites(%rip), %rax
	cmp	%rax, %rbx
	jae	1b
	xor	%edi, %edi			# and the trampoline, which is no place
	lea	user(%rip), %rsi
	call	put
#c|	incq	count(%rip)
	pop	%rbx
	ret
	.size	mend, .-mend

	.type	put, @function
put:	test	%rdi, %rdi			# a place, or the trampoline: for either the number is raised three times
	push	%rcx
#abce|	mov	$3, %ecx
#d|	mov	$4, %ecx
1:	incq	count(%rip)
	dec	%ecx
	jne	1b
	pop	%rcx
	ret
	.size	put, .-put
	.type	more, @function
more:	incq	count(%rip)
	ret
	.size	more, .-more
_etext:	int3

	.data
	.p2align 3
	.globl	__start_static_call_sites, __stop_static_call_sites
__start_static_call_sites:			# the place, its pointer
	.long	.Lone-., pointer-.
#a|	.long	.Ltwo-., pointer-.
#a|	.long	.Lthree-., pointer-.
__stop_static_call_sites:
	.quad	0
	.type	pointer, @object
pointer: .quad	user
	.size	pointer, .-pointer
	.type	count, @object
count:	.quad	0
	.size	count, .-count
