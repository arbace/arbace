// A .plt nothing asks for leaves nothing behind, not its alignment either, for what comes after it in the script.
	.text
	nop
	.data
	.byte	1, 2, 3
	.section .after, "aw"
	.byte	4
	.section .words, "aw"
	.balign	8
	.xword	behind, last
