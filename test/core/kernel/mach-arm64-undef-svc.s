# arm64 on the flat dialect (doc/core/SPEC.md §47.5, CRS23-A8-B23): a system call reads its registers as an instruction does: CNTVCT_EL0 left
# in x0 by sfp and passed to exit is refused at the svc.
# exit: 0
	.text
	.globl	_start
_start:	bl	sfp
	mov	x8, #93
	svc	#0
sfp:	mrs	x0, cntvct_el0
	ret
