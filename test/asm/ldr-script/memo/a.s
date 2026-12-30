/* A note between sections that are read only. */
	.section read_1, "a"
	.long 1
	.section small_1, "a", %note
	.balign 2
	.long 1
	.section read_2, "a"
	.long 1
