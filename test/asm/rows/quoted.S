/* lines that are a macro's argument, made a string. EPL-1.0, our own */
#define text(x) .ascii #x
	.data
	text(
	.byte 1
	.byte 2
	)
