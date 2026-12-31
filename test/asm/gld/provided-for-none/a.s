# what only the PROVIDE of a name defined elsewhere, or asked for by nobody, reads isn't provided itself
	.globl _start, own
	.text
_start:	ret
own:	ret
	.quad	asked
