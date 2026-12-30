# Symbols of every kind nm has a letter for, a quay's (bin/repr-asm nm-check). In each place a local name, one for everybody and a weak one.
	.macro berth where, flags, type, n
	.section \where, "\flags", %\type
quay_\n:	.byte \n
	.globl buoy_\n
buoy_\n:	.byte 0
	.weak wrack_\n
wrack_\n:	.byte 0
	.endm
	.macro slack where, flags, n
	.section \where, "\flags", %nobits
quay_\n:	.zero 1
	.globl buoy_\n
buoy_\n:	.zero 1
	.endm
	berth .text.crane, "ax", progbits, 1
	berth .hold, "aw", progbits, 2
	berth .chart, "a", progbits, 3
	slack .bilge, "aw", 4
	slack .fog, "", 5
	slack .fog_x, "x", 6
	slack .debug_fog, "", 7
	berth .debug_log, "", progbits, 8
	berth .debug_kept, "a", progbits, 9
	berth .linehand, "", progbits, 10
	berth .comment, "", progbits, 11
	berth .draft, "w", progbits, 12
	berth .debug_draft, "w", progbits, 13
	berth .pdata.a, "a", progbits, 14
	berth .edata, "aw", progbits, 15
	berth .idata.2, "ax", progbits, 16
	berth .drectve, "", progbits, 17
	berth .pdatax, "a", progbits, 18
	slack .pdata, "a", 19
	berth .mast, "awT", progbits, 20
	.text
	.irp n, pick, Pick2
	.type \n, %gnu_indirect_function
\n:	ret
	.endr
	.globl Pick2
	.type pick3, %gnu_indirect_function
	.weak pick3
pick3:	ret
	.data
	.type one_quay, %gnu_unique_object
one_quay:	.word 1
	.type weak_thing, %object
	.weak weak_thing
weak_thing:	.word 1
	.comm pool, 16, 8
tide_low = 3
	.globl tide_high
tide_high = 0xf000000000000000
	.weak tide_mean
tide_mean = 7
	.type far_thing, %object
	.weak far_thing, far_name
	.word zone, far_thing, far_name, asked
