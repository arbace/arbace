# asm-large-1225 (doc/core/SPEC.md §46.10): a frame of 9 MiB, past the stack's 8 MiB (Linux's RLIMIT_STACK): its store faults, as this processor's does
# exit: 139
	.text
	.globl	_start
_start:	mov	x9, #0x900000
	sub	sp, sp, x9
	str	xzr, [sp]
	mov	x0, #0
	mov	x8, #93
	svc	#0
