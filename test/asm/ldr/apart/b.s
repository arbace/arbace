# The second of the two. Our own, for ldr-check (EPL-1.0).
	.section .text.both,"axG",@progbits,band
	ret
	nop
	.section .rodata.few,"aM",@progbits,8
	.quad 13
	.section .rodata.same,"aM",@progbits,2
	.short 6
