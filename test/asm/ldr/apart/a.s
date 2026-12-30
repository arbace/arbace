# Two groups of one signature that aren't marked COMDAT, both of which stay, and entries to be merged whose sizes differ from file to file. Our own, for ldr-check (EPL-1.0).
	.section .text.both,"axG",@progbits,band
	nop
	.section .rodata.few,"aM",@progbits,4
	.long 11, 12
	.section .rodata.same,"aM",@progbits,2
	.short 5
