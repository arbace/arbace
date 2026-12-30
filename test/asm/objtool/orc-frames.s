# (korc-1226) the caller's stack pointer followed through what moves the stack: pushes, sums, a frame pointer, the compiler's realigned stacks, a
# change of stacks; where the caller's frame pointer is
# objtool: --orc
	.text
	.p2align 4
	.type pushes,@function
pushes:
	push %rbx
	push $1
	push $300
	push foo(%rip)
	pushf
	push %fs
	pop %fs
	popf
	pop foo(%rip)
	pop %rcx
	pop %rax
	pop %rbx
	ret
	.size pushes,.-pushes
	.p2align 4
	.type arithmetic,@function
arithmetic:
	sub $0x20,%rsp
	add $0x18,%rsp
	sub $-128,%rsp
	add $-128,%rsp
	sub $0x7000,%rsp
	add $0x7000,%rsp
	lea -0x20(%rsp),%rsp
	lea 0x20(%rsp),%rsp
	add $8,%rsp
	ret $8
	.size arithmetic,.-arithmetic
	.p2align 4
	.type by_register,@function
by_register:
	mov %rsp,%rax
	push %rcx
	sub $0x20,%rsp
	mov %rax,%rsp
	ret
	.size by_register,.-by_register
	.p2align 4
	.type lost_over_a_call,@function
lost_over_a_call:
	push %rbp
	push %rbx
	sub $0x18,%rsp
	lea 8(%rsp),%rax
	call g
	mov %rax,%rbx
	mov %rdi,0x18(%rbx)
	mov 0x18(%rbx),%rbp
	add $0x18,%rsp
	pop %rbx
	pop %rbp
	ret
	.size lost_over_a_call,.-lost_over_a_call
	.p2align 4
	.type kept_over_a_call,@function
kept_over_a_call:
	sub $0x18,%rsp
	push $0
	push %r8
	lea 0x10(%rsp),%r9
	call g
	mov %r9,%rsp
	add $0x18,%rsp
	ret
	.size kept_over_a_call,.-kept_over_a_call
	.p2align 4
	.type frame,@function
frame:
	push %rbp
	mov %rsp,%rbp
	push %r15
	push %rbx
	sub $0x40,%rsp
	call g
	and $-32,%rsp
	sub $0x40,%rsp
	call g
	lea -16(%rbp),%rsp
	pop %rbx
	pop %r15
	pop %rbp
	ret
	.size frame,.-frame
	.p2align 4
	.type frame_left,@function
frame_left:
	push %rbx
	push %rbp
	lea (%rsp),%rbp
	sub $0x10,%rsp
	leave
	pop %rbx
	jmp g
	.size frame_left,.-frame_left
	.p2align 4
	.type not_a_frame,@function
not_a_frame:
	push %rbp
	push %rbx
	mov %rsp,%rbp
	push %r12
	call g
	pop %r12
	pop %rbx
	pop %rbp
	ret
	.size not_a_frame,.-not_a_frame
	.p2align 4
	.type pointer_saved,@function
pointer_saved:
	sub $0x18,%rsp
	mov %rbp,0x10(%rsp)
	mov %rdi,%rbp
	call g
	mov 0x10(%rsp),%rbp
	add $0x18,%rsp
	ret
	.size pointer_saved,.-pointer_saved
	.p2align 4
	.type pointer_not_saved,@function
pointer_not_saved:
	mov %rsp,%rbp
	call g
	ret
	.size pointer_not_saved,.-pointer_not_saved
	.p2align 4
	.type pointer_saved_twice,@function
pointer_saved_twice:
	push %rbp
	push %rbp
	xor %ebp,%ebp
	add $8,%rsp
	pop %rbp
	ret
	.size pointer_saved_twice,.-pointer_saved_twice
	.p2align 4
	.type realigned,@function
realigned:
	lea 8(%rsp),%r10
	and $-32,%rsp
	push -8(%r10)
	push %rbp
	mov %rsp,%rbp
	push %r15
	push %r10
	sub $0x40,%rsp
	call g
	add $0x40,%rsp
	pop %r10
	pop %r15
	pop %rbp
	lea -8(%r10),%rsp
	ret
	.size realigned,.-realigned
	.p2align 4
	.type realigned_loaded,@function
realigned_loaded:
	lea 8(%rsp),%r10
	and $-16,%rsp
	push -8(%r10)
	push %rbp
	mov %rsp,%rbp
	push %r10
	sub $0x48,%rsp
	call g
	mov -8(%rbp),%r10
	leave
	lea -8(%r10),%rsp
	ret
	.size realigned_loaded,.-realigned_loaded
	.p2align 4
	.type list_end,@function
list_end:
	push %rbp
	sub $0x20,%rsp
	lea 0x10(%rsp),%rcx
1:	mov %rdx,0x10(%rcx)
	mov (%rcx),%rcx
	cmp %rcx,%rdx
	jne 1b
	add $0x20,%rsp
	pop %rbp
	ret
	.size list_end,.-list_end
	.p2align 4
	.type realigned_kept,@function
realigned_kept:
	push %r13
	lea 0x10(%rsp),%r13
	and $-32,%rsp
	push -8(%r13)
	push %rbp
	mov %rsp,%rbp
	push %r14
	push %r13
	sub $0x40,%rsp
	call g
	add $0x40,%rsp
	pop %r13
	pop %r14
	pop %rbp
	lea -0x10(%r13),%rsp
	pop %r13
	ret
	.size realigned_kept,.-realigned_kept
	.p2align 4
	.type another_stack,@function
another_stack:
	push %rbp
	push %rbx
mov %gs:top(%rip),%r11
	mov %rsp,(%r11)
	mov %r11,%rsp
	call g
	pop %rsp
	pop %rbx
	pop %rbp
	ret
	.size another_stack,.-another_stack
	.p2align 4
	.type another_task,@function
another_task:
	push %r12
	push %rbp
	mov %rsp,0x28(%rsi)
	mov %rdi,%r12
	call g
	mov 0x28(%r12),%rsp
	pop %rbp
	pop %r12
	ret
	.size another_task,.-another_task
	.p2align 4
	.type stores_beside,@function
stores_beside:
	push %rbp
	mov %rsp,%rbp
	sub $24,%rsp
	movb %cl,-1(%rbp)
	movw %cx,-2(%rbp)
	movl $0,-4(%rbp)
	movq $0,-8(%rbp)
	movb %cl,23(%rsp)
	call g
	add $24,%rsp
	pop %rbp
	ret
	.size stores_beside,.-stores_beside
	.p2align 4
	.type self_interrupt,@function
self_interrupt:
	mov %rsp,%rcx
	sub $0x28,%rsp
	lea 1f(%rip),%rdx
	mov %rdx,(%rsp)
	mov %cs,%eax
	mov %rax,8(%rsp)
	pushf
	pop 0x10(%rsp)
	mov %rcx,0x18(%rsp)
	mov %ss,%eax
	mov %rax,0x20(%rsp)
	iretq
	nop
1:	xor %eax,%eax
	ret
	.size self_interrupt,.-self_interrupt
	nop
	nop
	.section .data
	.quad 0
