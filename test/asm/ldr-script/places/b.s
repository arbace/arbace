/* The same kinds again, and a name the script gives. */
	.section warm.a, "ax"
	.balign 32
	.long 10
	.section row.big, "aw"
	.balign 32
	.quad rows_end
	.section row.small, "aw"
	.balign 8
	.quad 11
	.section late, "aw"
	.balign 8
	.quad nobody
	.section stray_room, "aw", %nobits
	.skip 3
	.section stray_read, "a"
	.balign 8
	.quad enter
