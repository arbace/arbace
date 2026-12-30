/* And in another order. */
	.section code_2, "ax"
	.long 2
	.section .debug_second, ""
	.long 2
	.section empty_2, "aw", %nobits
	.skip 4
	.section read_2, "a"
	.long 2
	.section told_2, ""
	.long 2
	.section written_2, "aw"
	.long 2
	.section read_1, "a"
	.long 2
