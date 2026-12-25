# x86i's hand-written program (emu-top-1224; emu's kernel and crt's checks of an address): the end of the user address space, 2^47 less a page.
# No byte written there is written (1), a byte past it EFAULT (2); a write from the stack that ends past it EFAULT whole, no part of it written (3);
# getrandom so (4, 5); mmap with MAP_FIXED at it ENOMEM (6), of a length past it ENOMEM (7); MAP_FIXED_NOREPLACE over a mapping EEXIST (8), its hint
# inside a page without MAP_FIXED the page's (9); munmap at it (10), over it (11): EINVAL; mprotect there ENOMEM (12). Before, the emulators'
# kernel wrote a buffer's first part, mapped past the end and answered munmap 0 there. Each line: a step's number and its value.
# exit: 0
# judge: cpu
# with: lib/hex.s
	.globl	_start
	.text
	.set	TOP, 0x7ffffffff000
_start:
	mov	$TOP, %rbx
	mov	$1, %edi
	mov	%rbx, %rsi
	xor	%edx, %edx
	mov	$1, %eax
	mov	$1, %ebp
	call	step
	mov	$1, %edi
	lea	1(%rbx), %rsi
	xor	%edx, %edx
	mov	$1, %eax
	mov	$2, %ebp
	call	step
	mov	$1, %edi
	mov	%rsp, %rsi
	mov	%rbx, %rdx
	sub	%rsp, %rdx
	inc	%rdx
	mov	$1, %eax
	mov	$3, %ebp
	call	step
	mov	%rbx, %rdi
	xor	%esi, %esi
	xor	%edx, %edx
	mov	$318, %eax
	mov	$4, %ebp
	call	step
	lea	1(%rbx), %rdi
	xor	%esi, %esi
	xor	%edx, %edx
	mov	$318, %eax
	mov	$5, %ebp
	call	step
	mov	%rbx, %rdi
	mov	$4096, %esi
	mov	$0x32, %r10d
	mov	$6, %ebp
	call	map
	xor	%edi, %edi
	lea	4096(%rbx), %rsi
	mov	$0x4022, %r10d
	mov	$7, %ebp
	call	map
	# 8: a page of its own, then the same place again; 9: a hint 5 past the place it left
	xor	%edi, %edi
	mov	$4096, %esi
	mov	$0x22, %r10d
	mov	$3, %edx
	mov	$-1, %r8
	xor	%r9d, %r9d
	mov	$9, %eax
	syscall
	mov	%rax, %r12
	mov	%rax, %rdi
	mov	$4096, %esi
	mov	$0x100022, %r10d
	mov	$8, %ebp
	call	map
	mov	%r12, %rdi
	mov	$4096, %esi
	mov	$11, %eax
	syscall
	lea	5(%r12), %rdi
	mov	$4096, %esi
	mov	$0x22, %r10d
	mov	$3, %edx
	mov	$-1, %r8
	xor	%r9d, %r9d
	mov	$9, %eax
	syscall
	sub	%r12, %rax
	mov	$9, %edi
	mov	%rax, %rsi
	call	put_hex2
	mov	%rbx, %rdi
	mov	$4096, %esi
	mov	$11, %eax
	mov	$10, %ebp
	call	step
	lea	-4096(%rbx), %rdi
	mov	$8192, %esi
	mov	$11, %eax
	mov	$11, %ebp
	call	step
	mov	%rbx, %rdi
	mov	$4096, %esi
	mov	$1, %edx
	mov	$10, %eax
	mov	$12, %ebp
	call	step
	xor	%edi, %edi
	call	sys_exit

# map: mmap(rdi, rsi, PROT_READ|PROT_WRITE, r10, -1, 0), step ebp
map:
	mov	$3, %edx
	mov	$-1, %r8
	xor	%r9d, %r9d
	mov	$9, %eax
# step: the system call as set up, its answer printed as step ebp's
step:
	syscall
	mov	%ebp, %edi
	mov	%rax, %rsi
	jmp	put_hex2
