# CRS23 row 36 (doc/core/SPEC.md §44.11): a thread made as musl's pthread_create makes it, clone in x86-64's order with
# CLONE_VM|CLONE_FS|CLONE_FILES|CLONE_SIGHAND|CLONE_THREAD|CLONE_SYSVSEM|CLONE_SETTLS|CLONE_PARENT_SETTID|CLONE_CHILD_CLEARTID: the child on
# its stack with FS its block (whose first word is its own address, as %fs:0 reads it), which waits for the parent by a loop that makes no
# system call; both count to 30000 through a call, each adding one to a shared word by lock cmpxchg as often; the parent waits on ctid by
# futex for the child's exit. The exit status 0, or the failing step's
# exit: 0
# stdout: "ok\n"
	.text
	.globl	_start
_start:	movl	$1, %r13d		# 1: clone; the parent gets the child's id, also at ptid
	movl	$0x3d0f00, %edi
	leaq	stktop(%rip), %rsi
	leaq	ptid(%rip), %rdx
	leaq	ctid(%rip), %r10
	leaq	tlsblk(%rip), %r8
	movq	%r8, tlsblk(%rip)
	movl	$1, ctid(%rip)
	movl	$56, %eax
	syscall
	testq	%rax, %rax
	jz	child
	js	fail
	movq	%rax, %r12
	movl	$2, %r13d		# 2: sched_yield lets the child run, which waits for ping by a loop of no system call; then ping
	movl	$24, %eax
	syscall
	movq	$1, ping(%rip)
	movl	$3, %r13d		# 3: the parent's count
	call	work
	cmpq	$30000, %r14
	jne	fail
	movl	$4, %r13d		# 4: futex(ctid, FUTEX_WAIT, value) until the child's exit clears ctid and wakes it
wait:	movl	ctid(%rip), %edx
	testl	%edx, %edx
	jz	3f
	leaq	ctid(%rip), %rdi
	xorl	%esi, %esi
	xorl	%r10d, %r10d
	movl	$202, %eax
	syscall
	jmp	wait
3:	movl	$5, %r13d		# 5: the child's FS and rsp; 6: its count; 7: the shared word; 8: its id at ptid; 9: ping seen
	cmpq	$1, seen(%rip)
	jne	fail
	movl	$6, %r13d
	cmpq	$30000, ccount(%rip)
	jne	fail
	movl	$7, %r13d
	cmpq	$60000, shared(%rip)
	jne	fail
	movl	$8, %r13d
	cmpl	%r12d, ptid(%rip)
	jne	fail
	movl	$9, %r13d
	cmpq	$1, pinged(%rip)
	jne	fail
	movl	$1, %edi
	leaq	okmsg(%rip), %rsi
	movl	$3, %edx
	movl	$1, %eax
	syscall
	xorl	%edi, %edi
	movl	$231, %eax
	syscall
fail:	movl	%r13d, %edi
	movl	$231, %eax
	syscall

	# the child: FS its block and rsp its stack seen; ping awaited by a loop of no system call and no bound (a bound is a wall-clock guess on a
	# processor: at load 21 on 8 cores, 10000000 turns ran out in 15 runs of 200 on arm64; and a cost on the evaluator: 100000000 turns took about 50 s
	# of its 60 under :no-yield, past them at load 30). The evaluator lets the parent run within one budget (10000 backward branches); under
	# :no-yield, ci's own count of them off, nothing does, and the run ends by ci's named fault, 142, whatever the load. Then its count, then its exit alone
child:	movl	$9, %ebx
	movq	%fs:0, %rax
	leaq	tlsblk(%rip), %rcx
	cmpq	%rcx, %rax
	jne	4f
	leaq	stktop(%rip), %rcx
	cmpq	%rcx, %rsp
	jne	4f
	movl	$1, %ebx
4:	movq	%rbx, seen(%rip)
1:	cmpq	$0, ping(%rip)
	je	1b
	movl	$1, %ebx
3:	movq	%rbx, pinged(%rip)
	call	work
	movq	%r14, ccount(%rip)
	xorl	%edi, %edi
	movl	$60, %eax
	syscall

# work: r14 counted to 30000 through a call of bump, and the shared word one more each time by a lock cmpxchg loop
work:	xorl	%r14d, %r14d
	movl	$30000, %r15d
5:	movq	%r14, %rdi
	call	bump
	movq	%rax, %r14
	movq	shared(%rip), %rax
6:	leaq	1(%rax), %rdx
	lock cmpxchgq	%rdx, shared(%rip)
	jne	6b
	decq	%r15
	jnz	5b
	ret
bump:	leaq	1(%rdi), %rax
	ret

	.data
	.p2align	3
ptid:	.quad	0
ctid:	.quad	0
seen:	.quad	0
ping:	.quad	0
pinged:	.quad	0
ccount:	.quad	0
shared:	.quad	0
tlsblk:	.quad	0, 0
okmsg:	.ascii	"ok\n"
	.bss
	.p2align	4
stk:	.zero	16384
stktop:
