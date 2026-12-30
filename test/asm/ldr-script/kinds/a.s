/* The kinds mixed, two sections of each. */
	.section written_1, "aw"
	.long 1
	.section told_1, ""
	.long 1
	.section read_1, "a"
	.long 1
	.section .debug_first, ""
	.long 1
	.section empty_1, "aw", %nobits
	.skip 4
	.section code_1, "ax"
	.long 1
