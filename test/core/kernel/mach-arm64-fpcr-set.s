# arm64 on the flat dialect (doc/core/SPEC.md §47.5): FPCR written, then read (CRS23-A8-B22): the write is refused by name, so the read
# that gives 0 never meets another value. A reader beside it changes nothing.
# exit: 0
	.text
	.globl	_start
_start:
	mov	x0, #0x400000
	msr	fpcr, x0
	mrs	x0, fpcr
	lsr	x0, x0, #22
	mov	x8, #93
	svc	#0
