# The table of offsets' name (korc-1226): what is asked for is the distance to it, and what stands before the field in its instruction is added. Our own (EPL-1.0).
	.text
here:	leaq	_GLOBAL_OFFSET_TABLE_(%rip), %rbx
	movabsq	$_GLOBAL_OFFSET_TABLE_, %rbx
	movl	$_GLOBAL_OFFSET_TABLE_ + 5, 8(%rbx)
	addq	$_GLOBAL_OFFSET_TABLE_, %rcx
	addq	$_GLOBAL_OFFSET_TABLE_ + (. - here), %rcx
	call	_GLOBAL_OFFSET_TABLE_
	.quad	_GLOBAL_OFFSET_TABLE_, _GLOBAL_OFFSET_TABLE_ - .
	.long	_GLOBAL_OFFSET_TABLE_
	.word	_GLOBAL_OFFSET_TABLE_
