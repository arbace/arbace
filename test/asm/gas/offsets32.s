# The table of offsets' name in a 32-bit object, as gcc's position-independent code asks for it (korc-1226). Our own (EPL-1.0).
# gas: --32
	.text
here:	call	thunk
	addl	$_GLOBAL_OFFSET_TABLE_, %ebx
	leal	mine@GOTOFF(%ebx), %eax
	addl	$_GLOBAL_OFFSET_TABLE_, %eax
	addl	$_GLOBAL_OFFSET_TABLE_ + 1, %ecx
	subl	$_GLOBAL_OFFSET_TABLE_ - ., %ecx
	movl	$_GLOBAL_OFFSET_TABLE_, 8(%ebx)
	leal	_GLOBAL_OFFSET_TABLE_(%ebx), %edx
	jmp	_GLOBAL_OFFSET_TABLE_
thunk:	ret
	.data
mine:	.long	_GLOBAL_OFFSET_TABLE_, _GLOBAL_OFFSET_TABLE_ - .
	.word	_GLOBAL_OFFSET_TABLE_
	.byte	_GLOBAL_OFFSET_TABLE_
