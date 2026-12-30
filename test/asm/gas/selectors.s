# (khost-1226) what GNU as writes of a selector's instructions in 64 bits, whose REX.W says nothing, of xchg's two registers, and of a branch to a symbol and a
# number, which is one to the symbol alone when the number comes to nought
	.text
	lsl %rax,%rax
	lsl %eax,%eax
	lsl %ax,%rax
	lsl %ax,%ax
	lslq %rax,%rax
	lsl (%rax),%rax
	lslq (%rax),%rax
	lsll (%rax),%eax
	lsl (%rax),%ax
	lsl %r9,%r10
	lar %rax,%rax
	lar %ax,%rax
	lar (%rax),%rax
	lar %r9,%r10
	mov %ds,%rax
	movq %ds,%rax
	mov %ds,%eax
	mov %ds,%ax
	movw %ds,%ax
	movl %ds,%eax
	mov %ds,(%rax)
	movw %ds,(%rax)
	mov %rax,%ds
	movq %rax,%ds
	mov %eax,%ds
	mov %ax,%ds
	movw %ax,%ds
	mov (%rax),%ds
	mov %r9,%ds
	mov %ds,%r9
	str %rax
	strq %rax
	str %eax
	str %ax
	sldt %rax
	sldtq %rax
	sldt %eax
	smsw %rax
	smswq %rax
	smsw %eax
	smsw %ax
	lldt %ax
	ltr %ax
	verr %ax
	push %fs
	pushq %fs
	sldt (%rax)
	smsw (%rax)
	str (%rax)
	mov %ds,sym(%rip)
	lsl sym(%rip),%rax
	lar 4(%rax,%rbx),%r8
	xchg %al,%ah
	xchg %ah,%al
	xchg %bl,%cl
	xchg %cl,%bl
	xchg %r8b,%bl
	xchg %ax,%bx
	xchg %cx,%bx
	xchg %bx,%cx
	xchg %eax,%ebx
	xchg %ecx,%ebx
	xchg %r8d,%ecx
	xchg %rcx,%rbx
	xchg %r14,%r15
	xchg %r15,%r14
	xchg %rbx,%r14
	xchg %rax,%r8
	xchg %eax,%eax
	xchg %rax,%rax
	xchg %r8,%r8
	xchg (%rax),%rbx
	xchg %rbx,(%rax)
	{load} xchg %rcx,%rbx
	{store} xchg %rcx,%rbx
	test %rcx,%rbx
	test %al,%ah
	.set i, 0
	.rept 3
	jmp foo + i*13
	jne foo + i*13
	.set i, i+1
	.endr
	jmp foo + 0
	jmp foo + 9
	jmp foo
	jmp foo + 1 - 1
	jne foo + 0
	jne foo
	call foo + 9
	call foo + 0
	jmp foo + 9*0
	jmp foo - 4
	jmp 0 + foo
here:	ret
	call here + 0
	jmp here + 0
	call here + i
	call ahead + 0
	.section .from,"ax"
	call here + 0
	jmp here + 0
	jmp here + i
	call ahead + 0
	jne ahead + i - 3
	.text
ahead:	ret
	.globl here,ahead
