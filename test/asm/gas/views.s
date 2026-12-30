# Which rows whose view must be 0 are written by their address again, which by an advance? Arbace's own, EPL-1.0.
# gas: --nocompress-debug-sections
	.file 1 "own.c"
	.text
	.loc 1 1 1 view -0
	nop
	.loc 1 3 1 view -0
	jmp away
	.loc 1 5 1 view -0
	.p2align 4,,10
	.loc 1 7 2 view -0
	nop
	.loc 1 9 1 view 0
	.loc 1 10 1 view -0
	nop
	.loc 1 12 1
	.loc 1 13 1 view -0
	.skip 300
away:	ret
	.p2align 5
	.loc 1 20 1 view -0
	ret

	.section .debug_info,"",@progbits
	.byte 0
