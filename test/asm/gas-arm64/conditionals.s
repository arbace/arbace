// What is passed over isn't read, but its blocks count; a macro's name is found in any case. Arbace's own, EPL-1.0.
	.macro Put_It a, b, c
	.ifnb \b
	mov \a, \b
	.endif
	.endm
	.macro both a, b, c
	Put_It \a, \b, \c
	put_it \a, #1
	.endm
	both x0
	both x1, x2
	.if 0
	.if ()
	mov x0, #1
	.endif
	mov x0, #2
	.else
	mov x0, #3
	.endif
	.if 1
	mov x0, #4
	.elseif ()
	mov x0, #5
	.endif
