# The other half of what a.s says. Our own, for gld-check (EPL-1.0).
	.globl shy_then_kept, kept_then_shy, kept_then_open, open_then_kept, inner_then_shy, both_shy
	.protected shy_then_kept, open_then_kept
	.hidden kept_then_shy, inner_then_shy, both_shy
	.data
shy_then_kept: .byte 1
kept_then_shy: .byte 2
kept_then_open: .byte 3
open_then_kept: .byte 4
inner_then_shy: .byte 5
both_shy: .byte 6
	.section .drop,"e",@progbits
	.byte 7
