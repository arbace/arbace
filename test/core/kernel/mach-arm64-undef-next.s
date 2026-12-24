# arm64 on the flat dialect (doc/core/SPEC.md §47.10; CRS23 arm64-diff, from a reader's probe): CNTVCT_EL0 read into x1, then a fall through into
# another function g that returns x1. undefined-at asks a function reached by a fall through what it reads: refused (mach-amd64-undef-next's twin).
# exit: 0
# judge: cpu
	.text
	.globl	_start
	.type	_start,@function
_start:	mrs	x1, cntvct_el0
	.globl	g
	.type	g,@function
g:	mov	x0, x1
	mov	x8, #93
	svc	#0
