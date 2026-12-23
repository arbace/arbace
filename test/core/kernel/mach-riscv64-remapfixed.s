# riscv64 on the flat dialect (doc/core/SPEC.md §44.13): mremap with MREMAP_FIXED, which Linux moves to the place given and crt refuses (EINVAL): a trap by name.
# exit: 0
	.text
	.globl	_start
_start:	li	a0, 0
	li	a1, 8192
	li	a2, 3
	li	a3, 0x22
	li	a4, -1
	li	a5, 0
	li	a7, 222
	ecall
	lui	t0, 1
	add	s1, a0, t0
	li	a1, 4096
	li	a2, 4096
	li	a3, 3
	mv	a4, s1
	li	a7, 216
	ecall
	xor	a0, a0, s1
	snez	a0, a0
	li	a7, 93
	ecall
