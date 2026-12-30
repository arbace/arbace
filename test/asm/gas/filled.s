# a section of merged entries ends with a whole one, or the power of two that divides its entries' size, in each of its subsections, and is
# aligned no more for it
	.section .longs, "aM", @progbits, 8
	.quad 5
	.value 6
.Lin:	.byte 7
	.section .wide, "aMS", @progbits, 4
	.byte 65
	.section .twelve, "aM", @progbits, 12
	.skip 13, 2
	.section .bytes, "aMS", @progbits, 1
	.asciz "odd"
	.section .steps, "axM", @progbits, 16
	ret
	.section .parts, "aM", @progbits, 8
	.byte 1
	.subsection 2
	.byte 3
	.subsection 1
	.byte 2, 2
	.section .whole, "aM", @progbits, 4
	.long 8
	.section .none, "aM", @progbits, 16
	.section .far, "aM", @progbits, 8
	.balign 64
	.byte 9
	.data
	.quad .Lin
