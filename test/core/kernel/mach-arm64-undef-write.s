# arm64 on the flat dialect (undef-any-1223, doc/core/SPEC.md §46.8): write with x2, its third argument, of no defined value (CNTVCT_EL0 read into
# it): write reads three (run.ae's `arity`), so it is refused by name, as before. Its descriptor is -1, so that the processor writes nothing.
# exit: 0
# judge: cpu
	.text
	.globl	_start
_start:	mrs	x2, cntvct_el0
	mov	x0, #-1
	adr	x1, msg
	mov	x8, #64
	svc	#0
	mov	x0, #0
	mov	x8, #93
	svc	#0
	.data
msg:	.ascii	"x"
