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
	.section .late,"ax",@progbits
	.subsection 2
	nop
	.long 2
	.previous
	.byte 3
	.balign 4
	nop
	.section .bare,"ax",@progbits
	.subsection 1
	nop
	.long 5
