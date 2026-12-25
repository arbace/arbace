# x86i's hand-written program (emu-host-map-1225; emu's kernel over crt's): a MAP_SHARED mapping of a file is the file itself, the host's own
# mapping (ARS93 (a) had it a copy, written back at msync, munmap and the end). A file of 8192 bytes, mapped twice whole, p and q: a byte stored through
# p, the file cut shorter and made longer, is 0 in p and in the file (5, 6); a byte stored, then pwrite64 over it, is the pwrite64's in both (7, 8);
# each mapping shows the other's store, the file both at once (9-11). Cut to 100 bytes: the rest of its page reads 0 (12), a load and a store in the
# page past it raise SIGBUS, si_code BUS_ADRERR and the address given (13, 14), pread64 into it answers EFAULT (15); longer again, it is there (16).
# MADV_DONTNEED keeps the file's bytes (17). Mapped to be run too: an instruction stored, run, stored over there and then through p,
# run each time (18). A page made PROT_NONE raises SIGSEGV, si_code SEGV_ACCERR (19; x86i said SEGV_MAPERR). The exit status 0, or
# the number of the step that failed; the CPU's is the judge. Its control: mapped MAP_PRIVATE (EMU_INJECT=private).
# lockstep: none (x86i's lockstep has a copy of a shared file's bytes, for the native's own stores are in the file: nothing of this is judged there)
# exit: 0
# judge: cpu
	.globl	_start
	.text
_start:
	mov	$1, %ebx
	mov	$257, %eax		# openat(AT_FDCWD, name, O_RDWR|O_CREAT|O_TRUNC, 0600)
	mov	$-100, %rdi
	lea	name(%rip), %rsi
	mov	$0x242, %edx
	mov	$0x180, %r10d
	syscall
	test	%rax, %rax
	js	fail
	mov	%rax, %r12
	mov	$2, %ebx
	mov	$8192, %esi
	call	cut
	mov	$3, %ebx
	mov	$3, %edx
	call	map
	mov	%rax, %r13
	mov	$4, %ebx
	mov	$3, %edx
	call	map
	mov	%rax, %r14
	# 5, 6: a store, the file shorter and longer
	mov	$5, %ebx
	movb	$'A', 5000(%r13)
	mov	$4096, %esi
	call	cut
	mov	$8192, %esi
	call	cut
	cmpb	$0, 5000(%r13)
	jne	fail
	mov	$6, %ebx
	mov	$5000, %r10d
	call	byte
	cmp	$0, %al
	jne	fail
	# 7, 8: a store, a pwrite64 over it
	mov	$7, %ebx
	movb	$'A', 10(%r13)
	mov	$18, %eax
	mov	%r12, %rdi
	lea	b(%rip), %rsi
	mov	$1, %edx
	mov	$10, %r10d
	syscall
	cmp	$1, %rax
	jne	fail
	cmpb	$'B', 10(%r13)
	jne	fail
	mov	$8, %ebx
	mov	$10, %r10d
	call	byte
	cmp	$'B', %al
	jne	fail
	# 9-11: two mappings and the file
	mov	$9, %ebx
	movb	$'D', 20(%r13)
	cmpb	$'D', 20(%r14)
	jne	fail
	mov	$10, %ebx
	movb	$'E', 21(%r14)
	cmpb	$'E', 21(%r13)
	jne	fail
	mov	$11, %ebx
	mov	$20, %r10d
	call	byte
	cmp	$'D', %al
	jne	fail
	# 12-15: past the file's end
	mov	$12, %ebx
	mov	$100, %esi
	call	cut
	cmpb	$0, 200(%r13)
	jne	fail
	mov	$13, %eax		# rt_sigaction(SIGBUS, act, 0, 8)
	mov	$7, %edi
	lea	act(%rip), %rsi
	xor	%edx, %edx
	mov	$8, %r10d
	syscall
	mov	$13, %ebx
	lea	1f(%rip), %rax
	mov	%rax, next(%rip)
	lea	4096(%r13), %r15
	movb	(%r15), %cl
1:	call	bus
	mov	$14, %ebx
	lea	1f(%rip), %rax
	mov	%rax, next(%rip)
	lea	5000(%r14), %r15
	movb	$1, (%r15)
1:	call	bus
	mov	$15, %ebx
	mov	$17, %eax
	mov	%r12, %rdi
	lea	4096(%r13), %rsi
	mov	$1, %edx
	xor	%r10d, %r10d
	syscall
	cmp	$-14, %rax
	jne	fail
	# 16: the page there again
	mov	$16, %ebx
	mov	$8192, %esi
	call	cut
	cmpb	$0, 4096(%r13)
	jne	fail
	movb	$'G', 4097(%r14)
	cmpb	$'G', 4097(%r13)
	jne	fail
	# 17: madvise(q, 8192, MADV_DONTNEED)
	mov	$17, %ebx
	mov	$28, %eax
	mov	%r14, %rdi
	mov	$8192, %esi
	mov	$4, %edx
	syscall
	test	%rax, %rax
	jnz	fail
	cmpb	$'G', 4097(%r14)
	jne	fail
	# 18: code in the file: mov $1, %eax; ret, then its 1 made 2 there and 3 through p
	mov	$18, %ebx
	mov	$7, %edx
	call	map
	mov	%rax, %r15
	movl	$0x000001b8, 64(%r15)
	movw	$0xc300, 68(%r15)
	lea	64(%r15), %rbp
	call	*%rbp
	cmp	$1, %eax
	jne	fail
	movb	$2, 65(%r15)
	call	*%rbp
	cmp	$2, %eax
	jne	fail
	movb	$3, 65(%r13)
	call	*%rbp
	cmp	$3, %eax
	jne	fail
	# 19: q's first page PROT_NONE: a load raises SIGSEGV, SEGV_ACCERR
	mov	$19, %ebx
	mov	$10, %eax
	mov	%r14, %rdi
	mov	$4096, %esi
	xor	%edx, %edx
	syscall
	test	%rax, %rax
	jnz	fail
	mov	$13, %eax
	mov	$11, %edi
	lea	act(%rip), %rsi
	xor	%edx, %edx
	mov	$8, %r10d
	syscall
	movl	$11, want(%rip)
	lea	1f(%rip), %rax
	mov	%rax, next(%rip)
	mov	%r14, %r15
	movb	(%r15), %cl
1:	call	bus
	# 20: the file removed
	mov	$20, %ebx
	mov	$87, %eax
	lea	name(%rip), %rdi
	syscall
	test	%rax, %rax
	jnz	fail
	xor	%ebx, %ebx
fail:	mov	%ebx, %edi
	mov	$231, %eax
	syscall

# cut: ftruncate(r12, rsi)
cut:	mov	$77, %eax
	mov	%r12, %rdi
	syscall
	test	%rax, %rax
	jnz	fail
	ret

# map: the file's 8192 bytes shared, edx their protection
map:	mov	$9, %eax
	xor	%edi, %edi
	mov	$8192, %esi
	mov	$1, %r10d
	mov	%r12, %r8
	xor	%r9d, %r9d
	syscall
	test	%rax, %rax
	js	fail
	ret

# byte: the file's byte at r10 (pread64)
byte:	mov	$17, %eax
	mov	%r12, %rdi
	lea	buf(%rip), %rsi
	mov	$1, %edx
	syscall
	cmp	$1, %rax
	jne	fail
	movb	buf(%rip), %al
	ret

# bus: one more signal, want's (SIGBUS, BUS_ADRERR; SIGSEGV, SEGV_ACCERR: both 2) at r15
bus:	mov	want(%rip), %eax
	cmp	%eax, sig(%rip)
	jne	fail
	cmpl	$2, code(%rip)
	jne	fail
	cmp	%r15, addr(%rip)
	jne	fail
	movl	$0, sig(%rip)
	ret

handler:
	mov	%edi, sig(%rip)
	mov	8(%rsi), %eax
	mov	%eax, code(%rip)
	mov	16(%rsi), %rax
	mov	%rax, addr(%rip)
	mov	next(%rip), %rax
	mov	%rax, 168(%rdx)
	ret
restorer:
	mov	$15, %eax
	syscall

	.data
name:	.asciz	"linux-host-map.tmp"
b:	.byte	'B'
buf:	.byte	0
	.balign	8
act:	.quad	handler, 0x04000004, restorer, 0
next:	.quad	0
addr:	.quad	0
sig:	.long	0
want:	.long	7
code:	.long	0
