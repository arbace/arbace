# CRS23 row 12 (doc/core/SPEC.md §44.6): mprotect takes PROT_EXEC from the page of the code that runs: this processor ends with 139 at the next instruction
# exit: 139
	.text
	.globl	_start
_start:	mov	x19, #1
	adrp	x0, _start
	and	x0, x0, #-4096
	mov	x1, #0x1000
	mov	x2, #1
	mov	x8, #226
	svc	#0
	cbnz	x0, fail
	mov	x0, #0
	mov	x8, #93
	svc	#0
fail:	mov	x0, x19
	mov	x8, #93
	svc	#0
