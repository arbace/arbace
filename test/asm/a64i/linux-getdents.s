# a64i's program (crt-calls-1225): getdents64 of a directory holding "." and ".." alone, as Linux 7.3's filldir64 answers: a buffer
# that is not mapped EFAULT, nothing taken; a count that holds no entry EINVAL; a buffer whose second entry runs into an unmapped page
# the first entry (24), the second then; the end 0; from 2^31 on the count is filldir64's int below 0, EINVAL, and its upper half
# is no part of it (an unsigned int: 2^32 + 4096 reads both, 48); at the end a count of 2^31 is 0. Before crt-calls-1225 crt took
# every entry and then faulted (the next read the end), and emu cut the count at the buffer's mapping (2^31 read both)
# with: lib/out.s
# exit: 0
# stdout: "0000000000000000\n"
# stdout: "fffffffffffffff2\n"
# stdout: "ffffffffffffffea\n"
# stdout: "0000000000000018\n"
# stdout: "0000000000000018\n"
# stdout: "0000000000000000\n"
# stdout: "0000000000000000\n"
# stdout: "ffffffffffffffea\n"
# stdout: "0000000000000030\n"
# stdout: "0000000000000000\n"
# stdout: "0000000000000000\n"
# stdout: "done.\n"
	.text
	.globl	_start
_start:
	// mkdirat(AT_FDCWD, dir, 0755)
	mov	x0, #-100
	adr	x1, dir
	mov	x2, #0755
	mov	x8, #34
	svc	#0
	bl	put_hex
	// fd = openat(AT_FDCWD, dir, O_RDONLY | O_DIRECTORY)
	mov	x0, #-100
	adr	x1, dir
	mov	x2, #0x4000
	mov	x3, #0
	mov	x8, #56
	svc	#0
	mov	x19, x0
	// two pages, the second unmapped: x20
	mov	x0, #0
	mov	x1, #8192
	mov	x2, #3
	mov	x3, #0x22
	mov	x4, #-1
	mov	x5, #0
	mov	x8, #222
	svc	#0
	mov	x20, x0
	add	x0, x20, #4096
	mov	x1, #4096
	mov	x8, #215
	svc	#0
	sub	sp, sp, #4096
	// getdents64(fd, 16, 4096): EFAULT
	mov	x0, x19
	mov	x1, #16
	mov	x2, #4096
	mov	x8, #61
	svc	#0
	bl	put_hex
	// getdents64(fd, buf, 1): EINVAL
	mov	x0, x19
	mov	x1, sp
	mov	x2, #1
	mov	x8, #61
	svc	#0
	bl	put_hex
	// getdents64(fd, page's end - 30, 4096): the first entry; then the second; then the end
	mov	x0, x19
	add	x1, x20, #4066
	mov	x2, #4096
	mov	x8, #61
	svc	#0
	bl	put_hex
	mov	x0, x19
	mov	x1, sp
	mov	x2, #4096
	mov	x8, #61
	svc	#0
	bl	put_hex
	mov	x0, x19
	mov	x1, sp
	mov	x2, #4096
	mov	x8, #61
	svc	#0
	bl	put_hex
	// lseek(fd, 0, SEEK_SET)
	mov	x0, x19
	mov	x1, #0
	mov	x2, #0
	mov	x8, #62
	svc	#0
	bl	put_hex
	// getdents64(fd, buf, 2^31): EINVAL; (2^32 + 4096): both; at the end (2^31): 0
	mov	x0, x19
	mov	x1, sp
	movz	x2, #0x8000, lsl #16
	mov	x8, #61
	svc	#0
	bl	put_hex
	mov	x0, x19
	mov	x1, sp
	movz	x2, #0x1000
	movk	x2, #1, lsl #32
	mov	x8, #61
	svc	#0
	bl	put_hex
	mov	x0, x19
	mov	x1, sp
	movz	x2, #0x8000, lsl #16
	mov	x8, #61
	svc	#0
	bl	put_hex
	add	sp, sp, #4096
	// close(fd); unlinkat(AT_FDCWD, dir, AT_REMOVEDIR)
	mov	x0, x19
	mov	x8, #57
	svc	#0
	mov	x0, #-100
	adr	x1, dir
	mov	x2, #0x200
	mov	x8, #35
	svc	#0
	bl	put_hex
	adr	x0, msg
	mov	x1, #6
	bl	put_str
	b	exit0
dir:	.asciz	"a64i-getdents.d"
msg:	.ascii	"done.\n"
	.balign	4
