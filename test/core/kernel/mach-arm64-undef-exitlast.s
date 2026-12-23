# arm64 on the flat dialect (undef-any-1223, doc/core/SPEC.md §46.8): exit as its function's last instruction, X1 of no defined value (CNTVCT_EL0
# read into it), and another function, g, after it in the text that reads X1 (spin-lock.arm64's __clone child). exit does not come back
# (run.ae's `ends`): nothing falls into g, and a trap by name stands after the call should it come back. It runs.
# exit: 3
# judge: cpu
	.text
	.globl	_start
	.type	_start,@function
_start:	mrs	x1, cntvct_el0
	mov	x0, #3
	mov	x8, #93
	svc	#0
	.globl	g
	.type	g,@function
g:	mov	x0, x1
	mov	x8, #93
	svc	#0
