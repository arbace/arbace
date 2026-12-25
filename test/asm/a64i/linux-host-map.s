# a64i's program (emu-host-map-1225; emu's kernel over crt's): a MAP_SHARED mapping of a file is the file itself, the host's own mapping
# (ARS93 (a) had it a copy, written back at msync, munmap and the end). A file of 8192 bytes, mapped twice whole, p and q: a byte stored through p, the
# file cut shorter and made longer, is 0 in p and in the file (5, 6); a byte stored, then pwrite64 over it, is the pwrite64's in both (7, 8); each
# mapping shows the other's store, the file both at once (9-11). Cut to 100 bytes: the rest of its page reads 0 (12), a load and a store in the page past
# it raise SIGBUS, si_code BUS_ADRERR and the address given (13, 14), pread64 into it answers EFAULT (15); longer again, it is there (16).
# MADV_DONTNEED keeps the file's bytes (17). The program started again with a letter (clone CLONE_VM|CLONE_VFORK, execve) maps the file, stores a byte
# and kills itself, SIGKILL: its byte is in the file and in p (18-20). The exit status 0, or the number of the step that failed. Its control:
# mapped MAP_PRIVATE (EMU_INJECT=private).
# lockstep: none (a64i's lockstep has a copy of a shared file's bytes, for the native's own stores are in the file: nothing of this is judged there)
# exit: 0
	.text
	.globl	_start
_start:
	ldr	x0, [sp]
	ldr	x24, [sp, #8]
	add	x25, sp, #16
	add	x25, x25, x0, lsl #3
	cmp	x0, #2
	b.eq	again
	mov	x19, #1
	mov	x2, #0x242
	bl	open
	mov	x20, x0
	mov	x19, #2
	mov	x1, #8192
	bl	cut
	mov	x19, #3
	bl	map
	mov	x21, x0
	mov	x19, #4
	bl	map
	mov	x22, x0
	// 5, 6: a store, the file shorter and longer
	mov	x19, #5
	mov	x9, #5000
	mov	w10, #65
	strb	w10, [x21, x9]
	mov	x1, #4096
	bl	cut
	mov	x1, #8192
	bl	cut
	mov	x9, #5000
	ldrb	w10, [x21, x9]
	cmp	w10, #0
	b.ne	fail
	mov	x19, #6
	mov	x3, #5000
	bl	byte
	cmp	w0, #0
	b.ne	fail
	// 7, 8: a store, a pwrite64 over it
	mov	x19, #7
	mov	x9, #10
	mov	w10, #65
	strb	w10, [x21, x9]
	mov	x0, x20
	adrp	x1, b
	add	x1, x1, :lo12:b
	mov	x2, #1
	mov	x3, #10
	mov	x8, #68
	svc	#0
	cmp	x0, #1
	b.ne	fail
	mov	x9, #10
	ldrb	w10, [x21, x9]
	cmp	w10, #66
	b.ne	fail
	mov	x19, #8
	mov	x3, #10
	bl	byte
	cmp	w0, #66
	b.ne	fail
	// 9-11: two mappings and the file
	mov	x19, #9
	mov	x9, #20
	mov	w10, #68
	strb	w10, [x21, x9]
	mov	x9, #20
	ldrb	w10, [x22, x9]
	cmp	w10, #68
	b.ne	fail
	mov	x19, #10
	mov	x9, #21
	mov	w10, #69
	strb	w10, [x22, x9]
	mov	x9, #21
	ldrb	w10, [x21, x9]
	cmp	w10, #69
	b.ne	fail
	mov	x19, #11
	mov	x3, #20
	bl	byte
	cmp	w0, #68
	b.ne	fail
	// 12-15: past the file's end
	mov	x19, #12
	mov	x1, #100
	bl	cut
	mov	x9, #200
	ldrb	w10, [x21, x9]
	cmp	w10, #0
	b.ne	fail
	mov	x0, #7			// rt_sigaction(SIGBUS, act, 0, 8)
	adrp	x1, act
	add	x1, x1, :lo12:act
	mov	x2, #0
	mov	x3, #8
	mov	x8, #134
	svc	#0
	cbnz	x0, fail
	mov	x19, #13
	adr	x9, 1f
	adrp	x10, next
	str	x9, [x10, :lo12:next]
	mov	x9, #4096
	add	x23, x21, x9
	ldrb	w10, [x23]
1:	bl	bus
	mov	x19, #14
	adr	x9, 1f
	adrp	x10, next
	str	x9, [x10, :lo12:next]
	mov	x9, #5000
	add	x23, x22, x9
	strb	wzr, [x23]
1:	bl	bus
	mov	x19, #15
	mov	x0, x20
	add	x1, x21, #4096
	mov	x2, #1
	mov	x3, #0
	mov	x8, #67
	svc	#0
	cmn	x0, #14
	b.ne	fail
	// 16: the page there again
	mov	x19, #16
	mov	x1, #8192
	bl	cut
	mov	x9, #4096
	ldrb	w10, [x21, x9]
	cmp	w10, #0
	b.ne	fail
	mov	x9, #4097
	mov	w10, #71
	strb	w10, [x22, x9]
	mov	x9, #4097
	ldrb	w10, [x21, x9]
	cmp	w10, #71
	b.ne	fail
	// 17: madvise(q, 8192, MADV_DONTNEED)
	mov	x19, #17
	mov	x0, x22
	mov	x1, #8192
	mov	x2, #4
	mov	x8, #233
	svc	#0
	cbnz	x0, fail
	mov	x9, #4097
	ldrb	w10, [x22, x9]
	cmp	w10, #71
	b.ne	fail
	// 18-20: the killed run
	mov	x19, #18
	mov	x0, #0x4111
	mov	x1, #0
	mov	x2, #0
	mov	x3, #0
	mov	x4, #0
	mov	x8, #220
	svc	#0
	cbz	x0, exec
	tbnz	x0, #63, fail
	adrp	x1, status
	add	x1, x1, :lo12:status
	mov	x2, #0
	mov	x3, #0
	mov	x8, #260
	svc	#0
	tbnz	x0, #63, fail
	adrp	x9, status
	ldr	w10, [x9, :lo12:status]
	cmp	w10, #9
	b.ne	fail
	mov	x19, #19
	mov	x3, #3000
	bl	byte
	cmp	w0, #75
	b.ne	fail
	mov	x19, #20
	mov	x9, #3000
	ldrb	w10, [x21, x9]
	cmp	w10, #75
	b.ne	fail
	// 21: the file removed
	mov	x19, #21
	mov	x0, #-100
	adrp	x1, name
	add	x1, x1, :lo12:name
	mov	x2, #0
	mov	x8, #35
	svc	#0
	cbnz	x0, fail
	mov	x19, #0
fail:	mov	x0, x19
out:	mov	x8, #94
	svc	#0

// exec: execve(argv[0], {argv[0], "k"}, its own environment)
exec:	mov	x0, x24
	adrp	x1, args
	add	x1, x1, :lo12:args
	str	x24, [x1]
	adrp	x9, letter
	add	x9, x9, :lo12:letter
	str	x9, [x1, #8]
	mov	x2, x25
	mov	x8, #221
	svc	#0
	mov	x0, #40
	b	out

// again: the child: the file mapped, 'K' at 3000, kill(getpid(), SIGKILL)
again:	mov	x19, #41
	mov	x2, #2
	bl	open
	mov	x20, x0
	bl	map
	mov	x9, #3000
	mov	w10, #75
	strb	w10, [x0, x9]
	mov	x8, #172
	svc	#0
	mov	x1, #9
	mov	x8, #129
	svc	#0
	b	fail

// open: openat(AT_FDCWD, name, x2, 0600)
open:	mov	x0, #-100
	adrp	x1, name
	add	x1, x1, :lo12:name
	mov	x3, #0x180
	mov	x8, #56
	svc	#0
	tbnz	x0, #63, fail
	ret

// cut: ftruncate(x20, x1)
cut:	mov	x0, x20
	mov	x8, #46
	svc	#0
	cbnz	x0, fail
	ret

// map: the file's 8192 bytes, readable and writable, shared
map:	mov	x0, #0
	mov	x1, #8192
	mov	x2, #3
	mov	x3, #1
	mov	x4, x20
	mov	x5, #0
	mov	x8, #222
	svc	#0
	tbnz	x0, #63, fail
	ret

// byte: the file's byte at x3 (pread64)
byte:	mov	x0, x20
	adrp	x1, buf
	add	x1, x1, :lo12:buf
	mov	x2, #1
	mov	x8, #67
	svc	#0
	cmp	x0, #1
	b.ne	fail
	ldrb	w0, [x1]
	ret

// bus: one more signal, SIGBUS with BUS_ADRERR at x23
bus:
	adrp	x9, sig
	add	x9, x9, :lo12:sig
	ldp	w10, w11, [x9]
	cmp	w10, #7
	b.ne	fail
	cmp	w11, #2
	b.ne	fail
	ldr	x10, [x9, #8]
	cmp	x10, x23
	b.ne	fail
	str	wzr, [x9]
	ret

handler:
	adrp	x9, sig
	add	x9, x9, :lo12:sig
	str	w0, [x9]
	ldr	w10, [x1, #8]
	str	w10, [x9, #4]
	ldr	x10, [x1, #16]
	str	x10, [x9, #8]
	adrp	x9, next
	ldr	x10, [x9, :lo12:next]
	str	x10, [x2, #440]
	ret
restorer:
	mov	x8, #139		// the forms have none for the kernel's own trampoline
	svc	#0

	.data
name:	.asciz	"linux-host-map.tmp"
letter:	.asciz	"k"
b:	.byte	66
buf:	.byte	0
	.balign	8
act:	.quad	handler, 0x04000004, restorer, 0
next:	.quad	0
sig:	.word	0, 0
	.quad	0
args:	.quad	0, 0, 0
status:	.quad	0
