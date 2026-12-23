# arm64 on the flat dialect (doc/core/SPEC.md §47.5, §47.13): FPCR written, then read (CRS23-A8-B22, amended by crs23-fpcr-1223): RMode,
# RP, is read back; the status is RMode
# (until crs23-fpcr-1223 the write was refused by name)
# exit: 1
	.text
	.globl	_start
_start:
	mov	x0, #0x400000
	msr	fpcr, x0
	mrs	x0, fpcr
	lsr	x0, x0, #22
	mov	x8, #93
	svc	#0
