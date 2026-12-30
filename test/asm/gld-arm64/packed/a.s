// How .relr.dyn packs: a word of a place, then words of 63 bits each; where a run ends, where a gap begins another word of a place.
	.text
here:	nop
	.data
	.balign	8
	.rept	65
	.xword	here
	.endr
	.zero	8 * 61
	.xword	here
	.zero	8 * 63
	.xword	here
	.zero	8 * 126
	.xword	here
	.zero	4
	.xword	here			// not in step with the ones before
	.zero	8
	.xword	here
	.zero	4
	.xword	here
