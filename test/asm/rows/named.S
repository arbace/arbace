/* a symbol of the table is a macro. EPL-1.0, our own */
#define base other
	.data
	.long base - . + (1)
	.long base - . + (2)
