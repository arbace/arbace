# Two builds of one program that notes where a function was called from (doc/asm/KERNEL-EMU-SURVEY.md, "Two compilers' builds"), of our own writing; from.sig
# says what is compared. The function that notes it is part of its caller's caller in one build. bin/repr-asm x86m-check makes the builds:
#   a  `copy` has in it `twice`, which has in it `take`: take's caller is copy's
#   b  each is a function: take's caller is twice. The same
#   c  b, but the place noted is one in `other`, which calls take, too, and is no part of copy
# with: lib/pc.s
	.globl	_start
	.text
	.type	_start, @function
_start:
	call	pc_init
	call	clone
	call	finish
	.size	_start, .-_start

	.type	clone, @function
clone:	call	copy
	ret
	.size	clone, .-clone

	.type	copy, @function
copy:
#a|	mov	(%rsp), %rdi
#a|	call	note
#bc|	call	twice
	ret
	.size	copy, .-copy

#bc|	.type	twice, @function
#bc|twice:	call	take
#bc|	ret
#bc|	.size	twice, .-twice

#bc|	.type	take, @function
#b|take:	mov	(%rsp), %rdi
#c|take:	lea	.Lother(%rip), %rdi
#bc|	call	note
#bc|	ret
#bc|	.size	take, .-take

#bc|	.type	other, @function
#bc|other:	call	take
#bc|.Lother: ret
#bc|	.size	other, .-other

	.type	note, @function
note:	mov	%rdi, noted(%rip)
	ret
	.size	note, .-note

	.bss
	.p2align 3
	.type	noted, @object
	.globl	noted
noted:	.skip	8
	.size	noted, .-noted
