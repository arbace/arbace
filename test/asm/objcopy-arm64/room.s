// Names that only relocations hold, of a part that goes and of one that stays; room without contents, in a segment of its own far behind the contents.
// Arbace's own, EPL-1.0.
	.text
	.globl begin, by_going, by_both, by_staying, by_nobody
begin:	nop
by_going:	ret
by_both:	ret
by_staying:	ret
by_nobody:	ret
	.bss
	.skip 48
	.section .going, ""
	.xword by_going, by_both
	.section .staying, ""
	.xword by_staying, by_both
