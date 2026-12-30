# a small real-mode blob: fields that hold its segment, a physical address, and an address counted from its start
	.code32
	.text
	.globl _start, spot
_start:	.long pa_spot
	.word real_mode_seg
	.word 0
	.long spot
	.long pa_spot + 4
	.word real_mode_seg
	.data
spot:	.long 1
	.section .out,"",@progbits
	.long pa_spot
