# mach-real-clang-1223 (doc/core/SPEC.md §44.13; clang's -Os zlib example on arm64, whose gzopen's open was no call passed on): the calls
# musl's fopen, fread, fclose and remove make, Linux's generic numbers as riscv64's: a file created by openat and written, opened again, read
# by readv into two buffers, unlinked by unlinkat, and gone: openat's ENOENT. arm64's own flags, which are not x86-64's: O_DIRECTORY (040000)
# on the file is ENOTDIR, and F_GETFL holds O_LARGEFILE (0400000), which Linux forces on a 64-bit open. The exit's status is the first that is
# wrong.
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
