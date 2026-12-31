/* lines that are a macro's argument, made a string. Our own */
#define text(x) .ascii #x
	.data
	text(
	.byte 1
	.byte 2
	)
