# An i386 shared object: what says where it is, once for all the objects that ask, places told from the table of offsets, a signal's frame. Our own, for gld-check (EPL-1.0).
	.text
	.globl count
	.type count, @function
count:
	.cfi_startproc
	pushl %ebx
	.cfi_def_cfa_offset 8
	.cfi_offset 3, -8
	call here.bx
	addl $_GLOBAL_OFFSET_TABLE_, %ebx
	leal own_data@GOTOFF(%ebx), %eax
	movl own_text@GOTOFF(%ebx), %ecx
	call inner@PLT
	call last
	popl %ebx
	.cfi_restore 3
	.cfi_def_cfa_offset 4
	ret
	.cfi_endproc
	.size count, .-count
	.weak old_count
	.set old_count, count
	.type inner, @function
	.globl inner
inner:
	.cfi_startproc
	nop
	ret
	.cfi_endproc
	.size inner, .-inner
	.section .rodata, "a"
own_text: .asciz "text"
	.data
own_data: .long 9
	.section .text.here.bx, "axG", @progbits, here.bx, comdat
	.globl here.bx
	.hidden here.bx
	.type here.bx, @function
here.bx:
	.cfi_startproc
	movl (%esp), %ebx
	ret
	.cfi_endproc
	.section .debug_ours, "", @progbits
	.long here.bx, count
	.section .note.own, "a", @note
	.long 4, 4, 1
	.asciz "Own"
	.long 0x20261227
