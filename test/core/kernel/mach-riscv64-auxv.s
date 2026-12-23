# mach-real-riscv64 (doc/core/SPEC.md §44.11): the auxiliary vector as a C library's start walks to it, past argv's end and the environment's:
# AT_PAGESZ (musl's malloc asks brk and mmap by it), AT_PHENT, AT_PHNUM and AT_PHDR, where the first header's virtual address of its own table or a
# segment is read (musl's thread-local storage), and AT_ENTRY. The exit's status is the first that is wrong.
# exit: 0
	.text
	.globl	_start
_start:	ld	t0, 0(sp)
	addi	t1, sp, 8
	slli	t0, t0, 3
	add	t1, t1, t0
	ld	t2, 0(t1)
	li	a0, 1
	bnez	t2, out
env:	addi	t1, t1, 8
	ld	t2, 0(t1)
	bnez	t2, env
	addi	t1, t1, 8
	li	s2, 0
	li	s3, 0
	li	s4, 0
	li	s5, 0
	li	s6, 0
next:	ld	t2, 0(t1)
	ld	t3, 8(t1)
	addi	t1, t1, 16
	beqz	t2, end
	li	t4, 3
	bne	t2, t4, 1f
	mv	s2, t3
1:	li	t4, 4
	bne	t2, t4, 1f
	mv	s3, t3
1:	li	t4, 5
	bne	t2, t4, 1f
	mv	s4, t3
1:	li	t4, 6
	bne	t2, t4, 1f
	mv	s5, t3
1:	li	t4, 9
	bne	t2, t4, next
	mv	s6, t3
	j	next
end:	li	a0, 2
	li	t4, 4096
	bne	s5, t4, out
	li	a0, 3
	li	t4, 56
	bne	s3, t4, out
	li	a0, 4
	la	t4, _start
	bne	s6, t4, out
	# the headers: a PT_LOAD among them holds _start
	li	a0, 5
	beqz	s2, out
	li	a0, 6
phdr:	beqz	s4, out
	lw	t2, 0(s2)
	li	t3, 1
	bne	t2, t3, 2f
	ld	t2, 16(s2)
	ld	t3, 40(s2)
	add	t3, t3, t2
	bltu	t4, t2, 2f
	bgeu	t4, t3, 2f
	li	a0, 0
	j	out
2:	add	s2, s2, s3
	addi	s4, s4, -1
	j	phdr
out:	li	a7, 93
	ecall
