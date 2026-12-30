// Do sections of one name stay apart when one is to be kept (SHF_GNU_RETAIN) and one not? Arbace's own, EPL-1.0.
	.section brook, "aw"
	.xword	1
	.section .rodata, "aR"
	.xword	2
	.section .note.creek, "aR", %note
	.xword	3
