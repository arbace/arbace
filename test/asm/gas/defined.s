# gas: --64
# (asm-cures-1230) What .ifdef knows: a common symbol, and no name of a register. What \+ says in .irp and .irpc, and in a repetition within one. The name of
# a section that is in a group is its symbol, the first of the name; the groups' own name stands last in the table of names.
	.text
	.comm	shared, 4
	.ifdef shared
	.byte 1
	.else
	.byte 2
	.endif
	.ifndef shared
	.byte 3
	.endif
	.set	r, %rbx
	.ifdef r
	.byte 4
	.else
	mov	r, %rax
	.endif
	.ifdef never
	.byte 5
	.endif
	.irp	q, a, b, c
	.ascii	"\q\+"
	.endr
	.irpc	q, xyz
	.ascii	"\q\+"
	.endr
	.irp	q, 1, 2
	.rept	2
	.byte	\+
	.endr
	.endr
	.quad	early
	.section early, "awG", @progbits, one, comdat
	.long	7
	.ifdef early
	.byte	1
	.endif
	.section early, "awG", @progbits, two, comdat
	.long	8
	.text
	.quad	early, early+4
