# a64i's program (crt-dir-share-1225): a directory's position is its open file description's, which an execve'd child shares, as Linux
# shares it. A directory of six files; getdents64 of 48 bytes gives two entries; a vfork child that execve's the program again, the
# descriptor 3 kept, reads two more by its own getdents64 of 48 bytes (its status 2); then the parent's read of 4096 gives the four
# left and the next 0; lseek to 0 and a read of 4096 gives all eight. crt listed the directory whole at the first read of each process:
# the parent read six after the child's two.
# with: lib/out.s
# lockstep: first-thread
# exit: 0
# stdout: "0000000000000002\n"
# stdout: "0000000000000200\n"
# stdout: "0000000000000004\n"
# stdout: "0000000000000000\n"
# stdout: "0000000000000008\n"
# stdout: "done.\n"
	.text
	.globl	_start
_start:
	ldr	x0, [sp]
	ldr	x19, [sp, #8]
	cmp	x0, #2
	b.eq	image
	adrp	x9, av
	add	x9, x9, :lo12:av
	str	x19, [x9]
	// mkdirat(AT_FDCWD, "ds.d", 0700); the six files ds.d/f0 .. ds.d/f5
	movn	x0, #99
	adr	x1, dname
	mov	x2, #0x1c0
	mov	x8, #34
	svc	#0
	mov	x20, #0
1:	adrp	x9, fname
	add	x9, x9, :lo12:fname
	add	w1, w20, #0x30
	strb	w1, [x9, #6]
	movn	x0, #99
	mov	x1, x9
	mov	x2, #0x41
	mov	x3, #0x180
	mov	x8, #56
	svc	#0
	mov	x8, #57
	svc	#0
	add	x20, x20, #1
	cmp	x20, #6
	b.ne	1b
	// fd = openat(AT_FDCWD, "ds.d", O_RDONLY|O_DIRECTORY): 3, kept over the execve
	movn	x0, #99
	adr	x1, dname
	mov	x2, #0x4000
	mov	x3, #0
	mov	x8, #56
	svc	#0
	mov	x21, x0
	// getdents64(fd, buf, 48): two entries
	mov	x0, x21
	mov	x2, #48
	bl	dents
	bl	put_hex
	// the child: clone(CLONE_VFORK|CLONE_VM|SIGCHLD), execve(argv[0], {argv[0], "s"}, {}); wait4: its status
	mov	x0, #0x4111
	mov	x1, #0
	mov	x2, #0
	mov	x3, #0
	mov	x4, #0
	mov	x8, #220
	svc	#0
	cbz	x0, child
	sub	sp, sp, #16
	mov	x1, sp
	mov	x2, #0
	mov	x3, #0
	mov	x8, #260
	svc	#0
	ldr	w0, [sp]
	add	sp, sp, #16
	bl	put_hex
	// the rest: four, then 0
	mov	x0, x21
	mov	x2, #4096
	bl	dents
	bl	put_hex
	mov	x0, x21
	mov	x2, #4096
	bl	dents
	bl	put_hex
	// lseek(fd, 0, SEEK_SET); all eight
	mov	x0, x21
	mov	x1, #0
	mov	x2, #0
	mov	x8, #62
	svc	#0
	mov	x0, x21
	mov	x2, #4096
	bl	dents
	bl	put_hex
	// the files and the directory removed
	mov	x20, #0
2:	adrp	x9, fname
	add	x9, x9, :lo12:fname
	add	w1, w20, #0x30
	strb	w1, [x9, #6]
	movn	x0, #99
	mov	x1, x9
	mov	x2, #0
	mov	x8, #35
	svc	#0
	add	x20, x20, #1
	cmp	x20, #6
	b.ne	2b
	movn	x0, #99
	adr	x1, dname
	mov	x2, #0x200
	mov	x8, #35
	svc	#0
	adr	x0, msg
	mov	x1, #6
	bl	put_str
	b	exit0
child:	mov	x0, x19
	adrp	x1, av
	add	x1, x1, :lo12:av
	adrp	x2, ev
	add	x2, x2, :lo12:ev
	mov	x8, #221
	svc	#0
	mov	x0, #99
	mov	x8, #93
	svc	#0
	// the image: getdents64(3, buf, 48), its entries the status
image:	mov	x0, #3
	mov	x2, #48
	bl	dents
	mov	x8, #93
	svc	#0
	// dents: getdents64(x0, buf, x2), the entries it gave in x0 (or its -errno)
dents:	adrp	x1, buf
	add	x1, x1, :lo12:buf
	mov	x8, #61
	svc	#0
	cmp	x0, #0
	b.le	4f
	mov	x9, x1
	add	x10, x1, x0
	mov	x0, #0
3:	ldrh	w11, [x9, #16]
	add	x9, x9, x11
	add	x0, x0, #1
	cmp	x9, x10
	b.lo	3b
4:	ret
dname:	.asciz	"ds.d"
msg:	.ascii	"done.\n"
	.balign	4
	.data
	.balign	8
av:	.quad	0, arg, 0
ev:	.quad	0
fname:	.asciz	"ds.d/fN"
arg:	.asciz	"s"
	.balign	8
buf:	.space	4096
