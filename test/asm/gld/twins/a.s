# Debugging information that names a place in a group's section by its own names, in the object whose copy stays. Our own, for gld-check (EPL-1.0).
	.globl _start
	.text
_start:	ret
	.section .text.pair,"axG",@progbits,pair,comdat
	.weak pair
pair:	.Lpair: nop
inside:	ret
	.section .rodata.pair,"aG",@progbits,pair,comdat
	.weak pair_words
pair_words: .Lwords: .long 1, 2
	.section .text.other,"axG",@progbits,other,comdat
	.weak other
other:	.Lother: nop
	ret
	.section .debug_info,"",@progbits
	.quad pair, inside, .Lpair + 1, .Lwords + 4, .Lother + 1
	.section .debug_ranges,"",@progbits
	.quad inside, .Lother
