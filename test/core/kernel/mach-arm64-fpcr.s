# arm64 on the flat dialect (doc/core/SPEC.md §47.5): FPCR read is 0, as Linux starts a program (CRS23-A8-B22): the status is FPCR's
# value plus 7, so a reading of any other value ends otherwise. libgcc's soft float reads it before each operation on long double.
# exit: 7
# judge: cpu
	.text
	.globl	_start
_start:
	mrs	x0, fpcr
	add	x0, x0, #7
	mov	x8, #93
	svc	#0
