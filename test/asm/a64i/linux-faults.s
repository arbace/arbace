# a64i's program (crt-dirfd-1225): a pipe's write and read across a page they cannot use, mremap of no mapping, F_SETOWN_EX and
# F_GETOWN_EX, FIGETBSZ of a directory. Three pages, the third unmapped: the second PROT_NONE, a write of 200 bytes from 96 before it
# is EFAULT and puts nothing in the pipe (a64i wrote the 96); the second PROT_READ, a read of 300 bytes into 96 before it EFAULT, the
# 300 left (a64i took 96); the second read-write, a read of 300 into 96 before the hole EFAULT, the 300 left (ci and a64i took 96);
# mremap of the hole, an old size of 4096 or 0, EFAULT (a64i: ENOMEM); F_SETOWN_EX and F_GETOWN_EX of F_OWNER_PID 0 and its type
# (EINVAL); FIGETBSZ of "." 0 (ENOTTY). mremap first; then a vfork child, whose clone ends the lockstep (fcntl, ioctl and the pipe's calls are the world's, the
# native's answers), and the rest.
# with: lib/out.s
# lockstep: first-thread
# exit: 0
# stdout: "fffffffffffffff2\n"
# stdout: "fffffffffffffff2\n"
# stdout: "0000000000000000\n"
# stdout: "0000000000000000\n"
# stdout: "0000000000000001\n"
# stdout: "0000000000000000\n"
# stdout: "fffffffffffffff2\n"
# stdout: "0000000000000000\n"
# stdout: "fffffffffffffff2\n"
# stdout: "000000000000012c\n"
# stdout: "fffffffffffffff2\n"
# stdout: "000000000000012c\n"
# stdout: "done.\n"
	.text
	.globl	_start
_start:
	sub	sp, sp, #512
	mov	x21, sp
	// mmap(0, 3 pages, RW, MAP_PRIVATE|MAP_ANONYMOUS, -1, 0) at x22; munmap(the third); pipe2(x21+256, 0)
	mov	x0, #0
	mov	x1, #0x3000
	mov	x2, #3
	mov	x3, #0x22
	movn	x4, #0
	mov	x5, #0
	mov	x8, #222
	svc	#0
	mov	x22, x0
	add	x0, x22, #0x2000
	mov	x1, #0x1000
	mov	x8, #215
	svc	#0
	add	x0, x21, #256
	mov	x1, #0
	mov	x8, #59
	svc	#0
	ldr	w23, [x21, #256]
	ldr	w24, [x21, #260]
	// mremap(the hole, 4096, 4096, 0) and mremap(the hole, 0, 4096, 0): EFAULT
	add	x0, x22, #0x2000
	mov	x1, #0x1000
	mov	x2, #0x1000
	mov	x3, #0
	mov	x8, #216
	svc	#0
	bl	put_hex
	add	x0, x22, #0x2000
	mov	x1, #0
	mov	x2, #0x1000
	mov	x3, #0
	mov	x8, #216
	svc	#0
	bl	put_hex
	// a vfork child that exits 0 at once, waited for: the lockstep ends at its clone (the world's fcntl, ioctl and pipe calls are the native's)
	mov	x0, #0x4111
	mov	x1, #0
	mov	x2, #0
	mov	x3, #0
	mov	x4, #0
	mov	x8, #220
	svc	#0
	cbnz	x0, 5f
	mov	x8, #93
	svc	#0
5:	mov	x1, #0
	mov	x2, #0
	mov	x3, #0
	mov	x8, #260
	svc	#0
	// fcntl(w, F_SETOWN_EX, {F_OWNER_PID, 0}): 0; fcntl(w, F_GETOWN_EX, x21+264): 0, its type F_OWNER_PID
	mov	x0, #1
	str	x0, [x21, #264]
	mov	x0, x24
	mov	x1, #15
	add	x2, x21, #264
	mov	x8, #25
	svc	#0
	bl	put_hex
	str	xzr, [x21, #264]
	mov	x0, x24
	mov	x1, #16
	add	x2, x21, #264
	mov	x8, #25
	svc	#0
	bl	put_hex
	ldr	w0, [x21, #264]
	bl	put_hex
	// openat(AT_FDCWD, ".", O_RDONLY|O_DIRECTORY); ioctl(it, FIGETBSZ, x21+272): 0
	movn	x0, #99
	adr	x1, dot
	mov	x2, #0x4000
	mov	x3, #0
	mov	x8, #56
	svc	#0
	mov	x1, #2
	add	x2, x21, #272
	mov	x8, #29
	svc	#0
	bl	put_hex
	// the second page PROT_NONE: write(w, page 2 - 96, 200): EFAULT; FIONREAD 0
	mov	x0, #0
	bl	prot
	mov	x0, x24
	add	x1, x22, #0x1000
	sub	x1, x1, #96
	mov	x2, #200
	mov	x8, #64
	svc	#0
	bl	put_hex
	bl	held
	// PROT_READ: 300 bytes written; read(r, page 2 - 96, 300): EFAULT; FIONREAD 300; drained
	mov	x0, #1
	bl	prot
	add	x25, x22, #0x1000
	bl	fill
	// read-write: 300 bytes written; read(r, the hole - 96, 300): EFAULT; FIONREAD 300; drained
	mov	x0, #3
	bl	prot
	add	x25, x22, #0x2000
	bl	fill
	add	sp, sp, #512
	adr	x0, msg
	mov	x1, #6
	bl	put_str
	b	exit0
	// prot: mprotect(the second page, x0)
prot:
	mov	x2, x0
	add	x0, x22, #0x1000
	mov	x1, #0x1000
	mov	x8, #226
	svc	#0
	ret
	// held: FIONREAD of the pipe put; its bytes read into the first page
held:
	mov	x26, x30
	mov	x0, x23
	movz	x1, #0x541b
	add	x2, x21, #280
	mov	x8, #29
	svc	#0
	ldr	w0, [x21, #280]
	bl	put_hex
	ldr	w2, [x21, #280]
	cbz	w2, 1f
	mov	x0, x23
	mov	x1, x22
	mov	x8, #63
	svc	#0
1:	mov	x30, x26
	ret
	// fill: 300 bytes of the first page written to the pipe, read(r, x25 - 96, 300) put, then held
fill:
	mov	x27, x30
	mov	x0, x24
	mov	x1, x22
	mov	x2, #300
	mov	x8, #64
	svc	#0
	mov	x0, x23
	sub	x1, x25, #96
	mov	x2, #300
	mov	x8, #63
	svc	#0
	bl	put_hex
	bl	held
	mov	x30, x27
	ret
dot:	.asciz	"."
msg:	.ascii	"done.\n"
	.balign	4
