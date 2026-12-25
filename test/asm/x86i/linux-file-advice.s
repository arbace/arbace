# x86i's program (emu-shared-atomics-1225): madvise and mremap of a file's mappings are the host's. A file of 12288 bytes, 'a' at 10, 'b' at 4106, 'c' at
# 8202, mapped shared (s) and private (v). MADV_DONTNEED of a private page written gives the file's byte back, the descriptor closed or not (3-5; zeros
# before); MADV_FREE of either is EINVAL (6, 7; 0 before); MADV_REMOVE of the private one EACCES (8), of the shared one a hole: 0 in the mapping and in
# the file, the next page kept (9-12; nothing done before); mremap of the shared one to its own size and to 5000 bytes keeps it in place, the third page
# gone (13-17; ENOMEM before). The exit status 0, or the number of the step that failed. Its control: EMU_INJECT=private, the shared one private.
# lockstep: none (x86i's lockstep has a copy of a shared file's bytes)
# exit: 0
# judge: cpu
	.text
	.globl	_start
_start:
	mov	$1, %ebx
	mov	$-100, %rdi
	lea	name(%rip), %rsi
	mov	$578, %rdx
	mov	$384, %r10
	mov	$257, %eax
	syscall
	test	%rax, %rax
	js	fail
	mov	%rax, %r12
	lea	0(%r12), %rdi
	mov	$12288, %rsi
	mov	$77, %eax
	syscall
	cmp	$0, %rax
	jne	fail
	lea	0(%r12), %rdi
	lea	abc(%rip), %rsi
	mov	$1, %rdx
	mov	$10, %r10
	mov	$18, %eax
	syscall
	cmp	$1, %rax
	jne	fail
	lea	0(%r12), %rdi
	lea	abc1(%rip), %rsi
	mov	$1, %rdx
	mov	$4106, %r10
	mov	$18, %eax
	syscall
	cmp	$1, %rax
	jne	fail
	lea	0(%r12), %rdi
	lea	abc2(%rip), %rsi
	mov	$1, %rdx
	mov	$8202, %r10
	mov	$18, %eax
	syscall
	cmp	$1, %rax
	jne	fail
	mov	$2, %ebx
	mov	$0, %rdi
	mov	$12288, %rsi
	mov	$3, %rdx
	mov	$1, %r10
	lea	0(%r12), %r8
	mov	$0, %r9
	mov	$9, %eax
	syscall
	test	%rax, %rax
	js	fail
	mov	%rax, %r13
	mov	$0, %rdi
	mov	$12288, %rsi
	mov	$3, %rdx
	mov	$2, %r10
	lea	0(%r12), %r8
	mov	$0, %r9
	mov	$9, %eax
	syscall
	test	%rax, %rax
	js	fail
	mov	%rax, %r14
	# 3-5: MADV_DONTNEED of the private one, its first two pages written
	mov	$3, %ebx
	movb	$120, 10(%r14)
	movb	$121, 4106(%r14)
	lea	0(%r14), %rdi
	mov	$4096, %rsi
	mov	$4, %rdx
	mov	$28, %eax
	syscall
	cmp	$0, %rax
	jne	fail
	cmpb	$97, 10(%r14)
	jne	fail
	mov	$4, %ebx
	cmpb	$121, 4106(%r14)
	jne	fail
	cmpb	$98, 4106(%r13)
	jne	fail
	mov	$5, %ebx
	lea	0(%r12), %rdi
	mov	$3, %eax
	syscall
	cmp	$0, %rax
	jne	fail
	lea	0(%r14), %rdi
	mov	$12288, %rsi
	mov	$4, %rdx
	mov	$28, %eax
	syscall
	cmp	$0, %rax
	jne	fail
	cmpb	$98, 4106(%r14)
	jne	fail
	mov	$-100, %rdi
	lea	name(%rip), %rsi
	mov	$2, %rdx
	mov	$0, %r10
	mov	$257, %eax
	syscall
	test	%rax, %rax
	js	fail
	mov	%rax, %r12
	# 6-8: MADV_FREE of both, MADV_REMOVE of the private one
	mov	$6, %ebx
	lea	0(%r13), %rdi
	mov	$4096, %rsi
	mov	$8, %rdx
	mov	$28, %eax
	syscall
	cmp	$-22, %rax
	jne	fail
	mov	$7, %ebx
	lea	0(%r14), %rdi
	mov	$4096, %rsi
	mov	$8, %rdx
	mov	$28, %eax
	syscall
	cmp	$-22, %rax
	jne	fail
	mov	$8, %ebx
	lea	0(%r14), %rdi
	mov	$4096, %rsi
	mov	$9, %rdx
	mov	$28, %eax
	syscall
	cmp	$-13, %rax
	jne	fail
	# 9-12: MADV_REMOVE of the shared one's first page
	mov	$9, %ebx
	lea	0(%r13), %rdi
	mov	$4096, %rsi
	mov	$9, %rdx
	mov	$28, %eax
	syscall
	cmp	$0, %rax
	jne	fail
	mov	$10, %ebx
	cmpb	$0, 10(%r13)
	jne	fail
	mov	$11, %ebx
	lea	0(%r12), %rdi
	lea	buf(%rip), %rsi
	mov	$1, %rdx
	mov	$10, %r10
	mov	$17, %eax
	syscall
	cmp	$1, %rax
	jne	fail
	cmpb	$0, buf(%rip)
	jne	fail
	mov	$12, %ebx
	lea	0(%r12), %rdi
	lea	buf(%rip), %rsi
	mov	$1, %rdx
	mov	$4106, %r10
	mov	$17, %eax
	syscall
	cmp	$1, %rax
	jne	fail
	cmpb	$98, buf(%rip)
	jne	fail
	cmpb	$98, 4106(%r13)
	jne	fail
	# 13-17: mremap in place, the same size and a smaller one
	mov	$13, %ebx
	lea	0(%r13), %rdi
	mov	$12288, %rsi
	mov	$12288, %rdx
	mov	$0, %r10
	mov	$25, %eax
	syscall
	cmp	%r13, %rax
	jne	fail
	cmpb	$99, 8202(%r13)
	jne	fail
	mov	$14, %ebx
	lea	0(%r13), %rdi
	mov	$12288, %rsi
	mov	$5000, %rdx
	mov	$0, %r10
	mov	$25, %eax
	syscall
	cmp	%r13, %rax
	jne	fail
	mov	$15, %ebx
	movb	$113, 4107(%r13)
	lea	0(%r12), %rdi
	lea	buf(%rip), %rsi
	mov	$1, %rdx
	mov	$4107, %r10
	mov	$17, %eax
	syscall
	cmp	$1, %rax
	jne	fail
	cmpb	$113, buf(%rip)
	jne	fail
	mov	$16, %ebx
	lea	0(%r12), %rdi
	lea	8192(%r13), %rsi
	mov	$1, %rdx
	mov	$0, %r10
	mov	$17, %eax
	syscall
	cmp	$-14, %rax
	jne	fail
	mov	$17, %ebx
	lea	0(%r13), %rdi
	mov	$12288, %rsi
	mov	$0, %rdx
	mov	$0, %r10
	mov	$25, %eax
	syscall
	cmp	$-22, %rax
	jne	fail
	mov	$18, %ebx
	mov	$-100, %rdi
	lea	name(%rip), %rsi
	mov	$0, %rdx
	mov	$263, %eax
	syscall
	cmp	$0, %rax
	jne	fail
	mov	$0, %ebx
fail:	mov	%ebx, %edi
	mov	$231, %eax
	syscall

	.data
name:	.asciz	"linux-file-advice.tmp"
abc:	.byte	97
abc1:	.byte	98
abc2:	.byte	99
buf:	.byte	0
