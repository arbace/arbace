# CRS23 row 36 (doc/core/SPEC.md §44.11): the maker of a thread keeps its own FS and GS. As musl has it, one function sets the segments' bases
# (arch_prctl, __set_thread_area) and another, which names neither, makes the thread (__clone, its call's number known in its block): the
# child's FS is its own block, its GS the parent's (Linux's copy_thread). The parent's own two bases are asked of the kernel after the call
# (ARCH_GET_FS, ARCH_GET_GS: 7 and 8 when one is another), then what the child saw and a read through each (9).
# exit: 0
# stdout: "ok\n"
	.text
	.globl	_start
_start:	leaq	mine(%rip), %rax
	movq	%rax, mine(%rip)
	movl	$0x1002, %edi
	leaq	mine(%rip), %rsi
	call	base
	leaq	other(%rip), %rax
	movq	%rax, other(%rip)
	movl	$0x1001, %edi
	leaq	other(%rip), %rsi
	call	base
	leaq	its(%rip), %rax
	movq	%rax, its(%rip)
	movl	$1, ctid(%rip)
	leaq	stktop(%rip), %rsi
	call	make
	testq	%rax, %rax
	js	bad
wait:	movl	ctid(%rip), %edx
	testl	%edx, %edx
	jz	3f
	leaq	ctid(%rip), %rdi
	xorl	%esi, %esi
	xorl	%r10d, %r10d
	movl	$202, %eax
	syscall
	jmp	wait
3:	movl	$0x1003, %edi
	leaq	got(%rip), %rsi
	call	base
	movl	$7, %edi
	leaq	mine(%rip), %rcx
	cmpq	%rcx, got(%rip)
	jne	end
	movl	$0x1004, %edi
	leaq	got(%rip), %rsi
	call	base
	movl	$8, %edi
	leaq	other(%rip), %rcx
	cmpq	%rcx, got(%rip)
	jne	end
	cmpq	$1, seen(%rip)
	jne	bad
	movq	%fs:0, %rax
	leaq	mine(%rip), %rcx
	cmpq	%rcx, %rax
	jne	bad
	movq	%gs:0, %rax
	leaq	other(%rip), %rcx
	cmpq	%rcx, %rax
	jne	bad
	movl	$1, %edi
	leaq	okmsg(%rip), %rsi
	movl	$3, %edx
	movl	$1, %eax
	syscall
	xorl	%edi, %edi
	movl	$231, %eax
	syscall
bad:	movl	$9, %edi
end:	movl	$231, %eax
	syscall
base:	movl	$158, %eax
	syscall
	ret
	# the flags of pthread_create; the child does not come back
make:	movl	$0x3d0f00, %edi
	leaq	ptid(%rip), %rdx
	leaq	ctid(%rip), %r10
	leaq	its(%rip), %r8
	movl	$56, %eax
	syscall
	testl	%eax, %eax
	jz	1f
	ret
1:	movq	%fs:0, %rax
	leaq	its(%rip), %rcx
	cmpq	%rcx, %rax
	jne	2f
	movl	$0x1004, %edi
	leaq	cgs(%rip), %rsi
	call	base
	leaq	other(%rip), %rcx
	cmpq	%rcx, cgs(%rip)
	jne	2f
	movq	$1, seen(%rip)
2:	xorl	%edi, %edi
	movl	$60, %eax
	syscall
	hlt
	.data
okmsg:	.ascii	"ok\n"
	.bss
	.p2align	4
mine:	.zero	64
other:	.zero	64
its:	.zero	64
seen:	.zero	8
got:	.zero	8
cgs:	.zero	8
ptid:	.zero	8
ctid:	.zero	8
	.p2align	4
stk:	.zero	16384
stktop:
