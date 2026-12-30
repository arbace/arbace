/* where the lines aren't a table's, or are one the text takes once more, or not at all. EPL-1.0, our own
	.byte 1
	.byte 2 */
	.data
/* one that a line's own ends
	.byte 20	/* here */
	.byte 21
	.byte 22
#if 0
	.byte 3
	.byte 4
#else
	.byte 5
	.byte 6
#endif
	.macro twice n
	.byte 7
	.byte 8
	.byte \n
	.endm
	twice 1
	twice 2
	.rept 3
	.long away - . + (1)
	.long away - . + (2)
	.endr
	.if 0
	.byte 9
	.byte 10
	.endif
#define never \
	.byte 11
	.byte 12
	.ascii "/*"
	.byte 13
	.byte 14
	.ascii "*/"
	.long __LINE__
