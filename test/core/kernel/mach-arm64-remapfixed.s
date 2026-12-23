# arm64 on the flat dialect (doc/core/SPEC.md §44.13; mach-real-clang-1223, which passes mremap on): mremap with MREMAP_FIXED, which Linux
# moves to the place given and crt refuses (EINVAL): a trap by name.
# exit: 0
	.text
	.globl	_start
_start:	mov	x0, #0
	mov	x1, #8192
	mov	x2, #3
	mov	x3, #0x22
	mov	x4, #-1
	mov	x5, #0
	mov	x8, #222
	svc	#0
	add	x19, x0, #4096
	mov	x1, #4096
	mov	x2, #4096
	mov	x3, #3
	mov	x4, x19
	mov	x8, #216
	svc	#0
	cmp	x0, x19
	cset	x0, ne
	mov	x8, #93
	svc	#0
