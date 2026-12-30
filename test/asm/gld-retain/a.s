# Is an output section marked to be kept (SHF_GNU_RETAIN) by its first input, and do sections of one name stay apart with -r? Arbace's own, EPL-1.0.
	.globl _start
	.text
_start:	ret
	.section fern, "awR"
	.byte 7
	.section moss, "aw"
	.byte 5
	.section reed, "awR"
	.section sedge, "aw"
	.byte 3
	.section lupin, "awR"
	.byte 2
