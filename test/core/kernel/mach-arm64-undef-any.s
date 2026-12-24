# arm64 on the flat dialect (doc/core/SPEC.md §47.5, CRS23-A8-B23): a call through a register is compared with the functions whose
# address the program takes, and the cells undefined at their returns are those of the same functions. sfp leaves CNTVCT_EL0 in x0 and is
# only called; g, whose address adr takes (in pick, so that the register is no number known at the call), sets x0: after blr, x0 is
# g's 5. Over every named function, sfp's undefined x0 would be
# read by the and before the svc.
# exit: 5
# judge: cpu
	.text
	.globl	_start
_start:	bl	pick
	mov	x9, x0
	bl	sfp
	blr	x9
	and	x0, x0, #0xff
	mov	x8, #93
	svc	#0
pick:	adr	x0, g
	ret
sfp:	mrs	x0, cntvct_el0
	ret
g:	mov	x0, #5
	ret
