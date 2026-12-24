# arm64 on the flat dialect (undef-any-1223, doc/core/SPEC.md §46.8): exit with x1 of no defined value (CNTVCT_EL0 read into it). exit reads one
# argument (run.ae's `arity`), x0, by its number known in the block: it runs. Before, a system call needed all six (__clone's child, spin-lock.arm64).
# exit: 5
# judge: cpu
	.text
	.globl	_start
_start:	mrs	x1, cntvct_el0
	mov	x0, #5
	mov	x8, #93
	svc	#0
