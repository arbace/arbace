/* a macro of the directive's name, and a symbol that is a number. EPL-1.0, our own */
	.data
	.set fixed, 40
	.long fixed - . + (1)
	.long fixed - . + (2)
	.macro .byte a, b
	.long 5
	.endm
	.byte 1
	.byte 2
