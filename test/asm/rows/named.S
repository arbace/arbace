/* a symbol of the table is a macro. Our own */
#define base other
	.data
	.long base - . + (1)
	.long base - . + (2)
