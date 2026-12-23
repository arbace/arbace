# mach-real-clang-1223 (doc/core/SPEC.md §44.13; clang's -Os zlib example on arm64, whose gzopen's open was no call passed on): the calls
# musl's fopen, fread, fclose and remove make, Linux's generic numbers as riscv64's: a file created by openat and written, opened again, read
# by readv into two buffers, unlinked by unlinkat, and gone: openat's ENOENT. arm64's own flags, which are not x86-64's: O_DIRECTORY (040000)
# on the file is ENOTDIR, and F_GETFL holds O_LARGEFILE (0400000), which Linux forces on a 64-bit open; F_SETFL of arm64's O_DIRECT
# (0200000), which F_GETFL gives back with O_LARGEFILE; CLOCK_REALTIME's clock_gettime over all ones, its seconds above 10^9 and below
# 2^32 (written, in their place, 64 bits) and its nanoseconds below 10^9; a page mremap made two, its word kept
# and its new end written. The exit's status is the first that is wrong.
# exit: 0
# stdout: "hello"
	.text
	.globl	_start
_start:	mov	x0, #-100
	adrp	x1, path
	add	x1, x1, :lo12:path
	mov	x2, #0x241
	mov	x3, #0x1b6
	mov	x8, #56
	svc	#0
	mov	x19, x0
	mov	x20, #1
	tbnz	x0, #63, out
	adrp	x1, text
	add	x1, x1, :lo12:text
	mov	x2, #5
	mov	x8, #64
	svc	#0
	mov	x20, #2
	cmp	x0, #5
	b.ne	out
	mov	x0, x19
	mov	x8, #57
	svc	#0
	mov	x0, #-100
	adrp	x1, path
	add	x1, x1, :lo12:path
	mov	x2, #0x4000
	mov	x8, #56
	svc	#0
	mov	x20, #7
	cmn	x0, #20
	b.ne	out
	mov	x0, #-100
	adrp	x1, path
	add	x1, x1, :lo12:path
	mov	x2, #0
	mov	x8, #56
	svc	#0
	mov	x19, x0
	mov	x20, #3
	tbnz	x0, #63, out
	mov	x0, x19
	mov	x1, #3
	mov	x8, #25
	svc	#0
	mov	x20, #8
	and	x0, x0, #0x3c000
	cmp	x0, #0x20000
	b.ne	out
	mov	x0, x19
	adrp	x1, iov
	add	x1, x1, :lo12:iov
	mov	x2, #2
	mov	x8, #65
	svc	#0
	mov	x20, #4
	cmp	x0, #5
	b.ne	out
	mov	x0, #1
	adrp	x1, one
	add	x1, x1, :lo12:one
	mov	x2, #5
	mov	x8, #64
	svc	#0
	mov	x0, x19
	mov	x1, #4
	mov	x2, #0x10000
	mov	x8, #25
	svc	#0
	mov	x20, #9
	cbnz	x0, out
	mov	x0, x19
	mov	x1, #3
	mov	x8, #25
	svc	#0
	mov	x20, #10
	and	x0, x0, #0x3c000
	cmp	x0, #0x30000
	b.ne	out
	adrp	x1, ts
	add	x1, x1, :lo12:ts
	mov	x2, #-1
	stp	x2, x2, [x1]
	mov	x0, #0
	mov	x8, #113
	svc	#0
	mov	x20, #11
	cbnz	x0, out
	adrp	x1, ts
	add	x1, x1, :lo12:ts
	ldp	x2, x4, [x1]
	mov	x3, #0xca00
	movk	x3, #0x3b9a, lsl #16
	cmp	x4, x3
	b.hs	out
	cmp	x2, x3
	b.ls	out
	lsr	x5, x2, #32
	cbnz	x5, out
	mov	x20, #12
	mov	x0, #0
	mov	x1, #4096
	mov	x2, #3
	mov	x3, #0x22
	mov	x4, #-1
	mov	x5, #0
	mov	x8, #222
	svc	#0
	tbnz	x0, #63, out
	mov	x21, x0
	mov	x2, #0x6b
	str	x2, [x21, #8]
	mov	x1, #4096
	mov	x2, #8192
	mov	x3, #1
	mov	x8, #216
	svc	#0
	mov	x20, #12
	tbnz	x0, #63, out
	ldr	x2, [x0, #8]
	str	x2, [x0, #8184]
	ldr	x3, [x0, #8184]
	cmp	x3, #0x6b
	b.ne	out
	mov	x0, #-100
	adrp	x1, path
	add	x1, x1, :lo12:path
	mov	x2, #0
	mov	x8, #35
	svc	#0
	mov	x20, #5
	cbnz	x0, out
	mov	x0, #-100
	adrp	x1, path
	add	x1, x1, :lo12:path
	mov	x2, #0
	mov	x8, #56
	svc	#0
	mov	x20, #6
	cmn	x0, #2
	b.ne	out
	mov	x20, #0
out:	mov	x0, x20
	mov	x8, #93
	svc	#0
	.section .rodata
path:	.asciz	"mach-arm64-files.tmp"
text:	.ascii	"hello"
	.data
	.p2align 3
iov:	.dword	one, 2
	.dword	one+2, 14
one:	.zero	16
ts:	.zero	16
