/* One aligned to more, one to as much; what is written comes behind two of them. */
	.section large, "a", %note
	.balign 16
	.long 2
	.section read_3, "a"
	.long 2
	.section small_2, "a", %note
	.balign 2
	.long 2
	.section written, "aw"
	.long 2
	.section read_4, "a"
	.long 2
