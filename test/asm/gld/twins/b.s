# The same group from another source: its sections stand the other way round under other names, the size of one is another. Our own, for gld-check (EPL-1.0).
	.text
	nop
	.section .rodata.renamed,"aG",@progbits,pair,comdat
	.weak pair_words
pair_words: .Lwords: .long 3, 4
	.section .text.renamed,"axG",@progbits,pair,comdat
	.weak pair
.Lpair:	nop
pair:
inside:	ret
	.section .text.other,"axG",@progbits,other,comdat
	.weak other
other:	.Lother: nop
	nop
	ret
	.section .debug_info,"",@progbits
	.quad pair, inside, .Lpair, .Lwords + 4, .Lother + 1
	.long inside
	.section .debug_ranges,"",@progbits
	.quad inside, .Lother
