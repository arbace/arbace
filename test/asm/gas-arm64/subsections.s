// The state is a section's, and each subsection ends in an alignment to nothing. Arbace's own, EPL-1.0.
	nop
	.long 1
	.subsection 2
	.long 2
	nop
	.previous
	.long 3
	nop
	.section .init,"ax",@progbits
	.byte 1
	.balign 4
	nop
	.byte 1
	.subsection 1
	.byte 1
	.data
	.byte 1
	.subsection 1
	.skip 2
	.text
	.byte 9
	.balign 8
	nop
