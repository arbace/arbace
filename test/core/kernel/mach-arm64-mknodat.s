# crt-wait-1224 (doc/core/SPEC.md §44.13): mknodat, the generic table's 33, which musl's mkfifo and mknod make (crt-fifo-1223): a FIFO made, there
# already the second time (EEXIST), a mode of no kind (EINVAL), the FIFO unlinked, and
# then gone. The exit's status is the first that is wrong.
# exit: 0
	.text
	.globl	_start
_start:	mov	x0, #-100
	adrp	x1, path
	add	x1, x1, :lo12:path
	mov	x2, #0x1180
	mov	x3, #0
	mov	x8, #33
	svc	#0
	mov	x20, #1
	cbnz	x0, out
	mov	x0, #-100
	adrp	x1, path
	add	x1, x1, :lo12:path
	mov	x2, #0x1180
	mov	x3, #0
	mov	x8, #33
	svc	#0
	mov	x20, #2
	cmn	x0, #17
	b.ne	out
	mov	x0, #-100
	adrp	x1, path
	add	x1, x1, :lo12:path
	mov	x2, #0x7000
	mov	x3, #0
	mov	x8, #33
	svc	#0
	mov	x20, #3
	cmn	x0, #22
	b.ne	out
	mov	x0, #-100
	adrp	x1, path
	add	x1, x1, :lo12:path
	mov	x2, #0
	mov	x8, #35
	svc	#0
	mov	x20, #4
	cbnz	x0, out
	mov	x0, #-100
	adrp	x1, path
	add	x1, x1, :lo12:path
	mov	x2, #0
	mov	x8, #35
	svc	#0
	mov	x20, #5
	cmn	x0, #2
	b.ne	out
	mov	x20, #0
out:	mov	x0, x20
	mov	x8, #93
	svc	#0
	.section .rodata
path:	.asciz	"mach-arm64-mknodat.tmp"
