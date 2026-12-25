# x86i's hand-written program (emu-shared-map-1224; emu's kernel): what a program stores through a MAP_SHARED file mapping reaches
# the file whatever becomes of its descriptors. A file of its own (the executable's name, ".shmap." and 16 letters of getrandom's), 12288 bytes:
# a mapping kept after close(2) of the only descriptor, a byte before msync and one before munmap (3-7); RLIMIT_NOFILE's soft limit 3, no
# descriptor free (dup EMFILE), then 1024, dup the lowest free number (8-14); the middle page of a mapping unmapped, then the last, then the
# first, the descriptor closed (15-18); two mappings of the file, each its byte, unmapped (19-21); 2,000 mappings at once under that limit, a
# byte through each, all unmapped, the bytes of the file counted (22, 23). Before, emu kept each mapping's file by a descriptor from 0x40000000 up,
# which crt refuses past RLIMIT_NOFILE, and dropped the refusal: no byte was written. Each line: a step's number and its value. The verdict:
# exit 0, stdout the CPU's.
# step-limit: 5400 (from 19 on two live mappings of the file, of which the lockstep has two copies, not judged: the sys mode compares the rest)
# exit: 0
# judge: cpu
# with: lib/hex.s
	.globl	_start
	.text
_start:
	mov	8(%rsp), %r12
	lea	name(%rip), %r13
	xor	%ecx, %ecx
1:	movb	(%r12,%rcx), %al
	test	%al, %al
	jz	2f
	movb	%al, (%r13,%rcx)
	inc	%rcx
	jmp	1b
2:	lea	suffix(%rip), %rsi
	xor	%edx, %edx
3:	movb	(%rsi,%rdx), %al
	movb	%al, (%r13,%rcx)
	inc	%rcx
	inc	%rdx
	cmp	$7, %rdx
	jb	3b
	mov	%rcx, %rbx
	lea	rnd(%rip), %rdi
	mov	$8, %esi
	xor	%edx, %edx
	mov	$318, %eax
	syscall
	mov	rnd(%rip), %r8
	mov	$16, %r9d
4:	mov	%r8, %rax
	and	$15, %eax
	add	$97, %eax
	movb	%al, (%r13,%rbx)
	inc	%rbx
	shr	$4, %r8
	dec	%r9d
	jnz	4b
	movb	$0, (%r13,%rbx)
	# 1: openat(AT_FDCWD, name, O_RDWR|O_CREAT|O_TRUNC, 0600), 3; 2: ftruncate to 12288
	mov	$-100, %rdi
	mov	%r13, %rsi
	mov	$0x242, %rdx
	mov	$0x180, %r10
	mov	$257, %eax
	syscall
	mov	%rax, %r14
	mov	$1, %edi
	mov	%rax, %rsi
	call	put_hex2
	mov	%r14, %rdi
	mov	$12288, %rsi
	mov	$77, %eax
	syscall
	mov	$2, %edi
	mov	%rax, %rsi
	call	put_hex2
	# 3: the only descriptor closed; 'C' at 3; 4: msync MS_SYNC; 'D' at 4; 5: munmap; 6: the file opened again; 7: its bytes
	mov	$0, %rdi
	mov	$12288, %rsi
	mov	$3, %rdx
	mov	$1, %r10
	mov	%r14, %r8
	mov	$0, %r9
	mov	$9, %eax
	syscall
	mov	%rax, %r15
	mov	%r14, %rdi
	mov	$3, %eax
	syscall
	mov	$3, %edi
	mov	%rax, %rsi
	call	put_hex2
	movb	$0x43, 3(%r15)
	mov	%r15, %rdi
	mov	$12288, %rsi
	mov	$4, %rdx
	mov	$26, %eax
	syscall
	mov	$4, %edi
	mov	%rax, %rsi
	call	put_hex2
	movb	$0x44, 4(%r15)
	mov	%r15, %rdi
	mov	$12288, %rsi
	mov	$11, %eax
	syscall
	mov	$5, %edi
	mov	%rax, %rsi
	call	put_hex2
	mov	$-100, %rdi
	mov	%r13, %rsi
	mov	$2, %rdx
	mov	$0, %r10
	mov	$257, %eax
	syscall
	mov	%rax, %r14
	mov	$6, %edi
	mov	%rax, %rsi
	call	put_hex2
	mov	$0, %esi
	mov	$7, %edi
	call	show8
	# 8: prlimit64(0, RLIMIT_NOFILE, 3 with the hard limit it has); 9: dup EMFILE; 'E' at 5; 10: munmap; 11: the file
	mov	$0, %rdi
	mov	$7, %rsi
	mov	$0, %rdx
	lea	lim(%rip), %r10
	mov	$302, %eax
	syscall
	movq	$3, lim(%rip)
	mov	$0, %rdi
	mov	$7, %rsi
	lea	lim(%rip), %rdx
	mov	$0, %r10
	mov	$302, %eax
	syscall
	mov	$8, %edi
	mov	%rax, %rsi
	call	put_hex2
	mov	$0, %rdi
	mov	$12288, %rsi
	mov	$3, %rdx
	mov	$1, %r10
	mov	%r14, %r8
	mov	$0, %r9
	mov	$9, %eax
	syscall
	mov	%rax, %r15
	mov	%r14, %rdi
	mov	$32, %eax
	syscall
	mov	$9, %edi
	mov	%rax, %rsi
	call	put_hex2
	movb	$0x45, 5(%r15)
	mov	%r15, %rdi
	mov	$12288, %rsi
	mov	$11, %eax
	syscall
	mov	$10, %edi
	mov	%rax, %rsi
	call	put_hex2
	mov	$0, %esi
	mov	$11, %edi
	call	show8
	# 12: the limit 1024; 13: dup 4, closed; 'F' at 6 through a mapping made with it; 14: msync
	movq	$1024, lim(%rip)
	mov	$0, %rdi
	mov	$7, %rsi
	lea	lim(%rip), %rdx
	mov	$0, %r10
	mov	$302, %eax
	syscall
	mov	$12, %edi
	mov	%rax, %rsi
	call	put_hex2
	mov	$0, %rdi
	mov	$12288, %rsi
	mov	$3, %rdx
	mov	$1, %r10
	mov	%r14, %r8
	mov	$0, %r9
	mov	$9, %eax
	syscall
	mov	%rax, %r15
	mov	%r14, %rdi
	mov	$32, %eax
	syscall
	mov	$13, %edi
	mov	%rax, %rsi
	call	put_hex2
	mov	$4, %rdi
	mov	$3, %eax
	syscall
	movb	$0x46, 6(%r15)
	mov	%r15, %rdi
	mov	$12288, %rsi
	mov	$4, %rdx
	mov	$26, %eax
	syscall
	mov	$14, %edi
	mov	%rax, %rsi
	call	put_hex2
	mov	%r15, %rdi
	mov	$12288, %rsi
	mov	$11, %eax
	syscall
	# three pages mapped, the descriptor closed; 'G', 'H', 'I' at 7 of each; 15: the middle one unmapped, the last, the first; the file: 16, 17, 18
	mov	$0, %rdi
	mov	$12288, %rsi
	mov	$3, %rdx
	mov	$1, %r10
	mov	%r14, %r8
	mov	$0, %r9
	mov	$9, %eax
	syscall
	mov	%rax, %r15
	mov	%r14, %rdi
	mov	$3, %eax
	syscall
	movb	$0x47, 7(%r15)
	movb	$0x48, 4103(%r15)
	movb	$0x49, 8199(%r15)
	lea	4096(%r15), %rbp
	mov	%rbp, %rdi
	mov	$4096, %rsi
	mov	$11, %eax
	syscall
	mov	$15, %edi
	mov	%rax, %rsi
	call	put_hex2
	lea	8192(%r15), %rbp
	mov	%rbp, %rdi
	mov	$4096, %rsi
	mov	$11, %eax
	syscall
	mov	%r15, %rdi
	mov	$4096, %rsi
	mov	$11, %eax
	syscall
	mov	$-100, %rdi
	mov	%r13, %rsi
	mov	$2, %rdx
	mov	$0, %r10
	mov	$257, %eax
	syscall
	mov	%rax, %r14
	mov	$0, %esi
	mov	$16, %edi
	call	show8
	mov	$4096, %esi
	mov	$17, %edi
	call	show8
	mov	$8192, %esi
	mov	$18, %edi
	call	show8
	# two mappings: 'A' at 1 through one, 'B' at 2 through the other; 19, 20: munmap; 21: the file at 0
	mov	$0, %rdi
	mov	$12288, %rsi
	mov	$3, %rdx
	mov	$1, %r10
	mov	%r14, %r8
	mov	$0, %r9
	mov	$9, %eax
	syscall
	mov	%rax, %r15
	mov	$0, %rdi
	mov	$12288, %rsi
	mov	$3, %rdx
	mov	$1, %r10
	mov	%r14, %r8
	mov	$0, %r9
	mov	$9, %eax
	syscall
	mov	%rax, %rbp
	movb	$0x41, 1(%r15)
	movb	$0x42, 2(%rbp)
	mov	%r15, %rdi
	mov	$12288, %rsi
	mov	$11, %eax
	syscall
	mov	$19, %edi
	mov	%rax, %rsi
	call	put_hex2
	mov	%rbp, %rdi
	mov	$12288, %rsi
	mov	$11, %eax
	syscall
	mov	$20, %edi
	mov	%rax, %rsi
	call	put_hex2
	mov	$0, %esi
	mov	$21, %edi
	call	show8
	# 22: 2,000 mappings at once, those made; the i-th stores i's low byte | 1 at 16 + i; all unmapped; 23: the bytes the file has
	xor	%ebx, %ebx
	xor	%ebp, %ebp
5:
	mov	$0, %rdi
	mov	$12288, %rsi
	mov	$3, %rdx
	mov	$1, %r10
	mov	%r14, %r8
	mov	$0, %r9
	mov	$9, %eax
	syscall
	lea	maps(%rip), %rcx
	mov	%rax, (%rcx,%rbx,8)
	cmp	$-4095, %rax
	jae	6f
	inc	%ebp
	mov	%ebx, %edx
	or	$1, %edx
	movb	%dl, 16(%rax,%rbx)
6:	inc	%ebx
	cmp	$2000, %ebx
	jb	5b
	mov	%rbp, %rax
	mov	$22, %edi
	mov	%rax, %rsi
	call	put_hex2
	xor	%ebx, %ebx
7:	lea	maps(%rip), %rcx
	mov	(%rcx,%rbx,8), %rdi
	mov	$12288, %esi
	mov	$11, %eax
	syscall
	inc	%ebx
	cmp	$2000, %ebx
	jb	7b
	lea	page(%rip), %rsi
	mov	%r14, %rdi
	lea	page(%rip), %rsi
	mov	$2016, %rdx
	mov	$0, %r10
	mov	$17, %eax
	syscall
	xor	%ebx, %ebx
	xor	%eax, %eax
	lea	page(%rip), %rcx
8:	mov	%ebx, %edx
	or	$1, %edx
	cmpb	%dl, 16(%rcx,%rbx)
	jne	9f
	inc	%eax
9:	inc	%ebx
	cmp	$2000, %ebx
	jb	8b
	mov	$23, %edi
	mov	%rax, %rsi
	call	put_hex2
	# 24: the file removed
	mov	$-100, %rdi
	mov	%r13, %rsi
	mov	$0, %rdx
	mov	$263, %eax
	syscall
	mov	$24, %edi
	mov	%rax, %rsi
	call	put_hex2
	xor	%edi, %edi
	call	sys_exit

# show8: put_hex2(rdi, the 8 bytes of r14's file at offset rsi: pread64 into buf, zero first)
show8:
	push	%rdi
	movq	$0, buf(%rip)
	mov	%rsi, %r10
	mov	%r14, %rdi
	lea	buf(%rip), %rsi
	mov	$8, %edx
	mov	$17, %eax
	syscall
	pop	%rdi
	mov	buf(%rip), %rsi
	call	put_hex2
	ret

	.section .rodata
suffix:	.ascii	".shmap."

	.bss
	.align	8
rnd:	.skip	8
buf:	.skip	8
lim:	.skip	16
maps:	.skip	16000
page:	.skip	4096
name:	.skip	4096
