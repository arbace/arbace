// Is an output section marked to be kept (SHF_GNU_RETAIN) when one of its inputs is, and which one? What is left of an INFO section's flags? Arbace's own, EPL-1.0.
	.section fern, "awR"
	.hword	7
	.section moss, "aw"
	.hword	5
	.section reed, "awR"
	.section sedge, "aw"
	.section rush, "aR"
	.byte	9
	.section iris, "MSR", %progbits, 1
	.asciz	"iris"
	.section lupin, "aw"
	.byte	2
	.section lily, "aw"
	.byte	3
	.section lotus, "awR"
	.byte	4
