# arm64 on the flat dialect (doc/core/SPEC.md §47.11; CRS23 mach-real-arm64, musl's libc_start_init): a bl to the first byte after its own
# section, where the next section's function begins (musl's bl _init, .init laid after .text). Such a place is the next section's, by its
# address, never the section's end (before the cure it was named :end, and flat's code-of crashed). The processor: 6.
# exit: 6
# judge: cpu
	.text
	.globl	_start
	.type	_start,@function
_start:	bl	tail
	mov	x8, #93
	svc	#0
	.section	.init,"ax",@progbits
	.globl	tail
	.type	tail,@function
tail:	mov	x0, #6
	ret
