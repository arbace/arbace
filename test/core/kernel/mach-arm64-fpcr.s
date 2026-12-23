# arm64 on the flat dialect (doc/core/SPEC.md §47.5): FPCR read, which the table refuses by name: the default rounding mode alone, no other.
# exit: 0
	.text
	.globl	_start
_start:
	mrs	x0, fpcr
	mov	x0, #0
	mov	x8, #93
	svc	#0
