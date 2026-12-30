/* Sections a script lays out with a counter of its own, and some it has no word about. */
	.section warm.b, "ax"
	.balign 8
	.globl enter
enter:	.long 1, 2, 3
	.section row.small, "aw"
	.balign 4
	.long 4
	.section row.big, "aw"
	.balign 64
	.quad rows_begin
	.quad rows_big
	.section row.first, "aw"
	.byte 5
	.section still, "a"
	.balign 2
	.short 6
	.section stray_read, "a"
	.balign 4
	.long still_begin - .
	.byte 7
	.section stray_write, "aw"
	.byte 8
	.section room.a, "aw", %nobits
	.balign 16
	.skip 20
	.hidden rows_end
	.section stray_code, "ax"
	.balign 4
	.long 9
