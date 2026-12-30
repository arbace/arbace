# What the code says of its stack where nobody could follow it (doc/asm/KERNEL-OBJTOOL-SURVEY.md §6.1): each case in a section named after what it asks, a label at each place
# that is spoken of, and all that is said of them at the end, a line a place. Arbace's own, EPL-1.0.
# objtool: --orc

# STACK PLACE KIND BASE AWAY SIGNAL: a row of .discard.unwind_hints: at PLACE the stack is of KIND, counted from the register BASE plus AWAY, SIGNAL 1 when an
# interrupt entered the frame
	.macro STACK place kind base=0 away=0 signal=0
	.section .discard.unwind_hints,"",@progbits
	.balign 4
	.long \place - ., (\away & 0xffff) + (\base << 16) + (\kind << 24), \signal
	.previous
	.endm
	.Ldx = 2
	.Lsp = 3
	.Ldi = 5
	.Lr10 = 6
	.Lsp_cell = 9

# nothing is known from the beginning on: no row
	.section .undefined,"ax",@progbits
.Lunknown:
	mov %rdi, %rsp
	call g
	ud2

# the outermost code: its row holds for all of it, whatever is pushed
	.section .end,"ax",@progbits
.Loutermost:
	push %rdi
	call h
	ud2

# saved registers on the stack, pushed over, then found from one register after another; before the first word about it there is nothing
	.section .registers,"ax",@progbits
	cld
.Lall_saved:
	push %rcx
	push %rbp
	mov %rsp, %rbp
	call g
	pop %rbp
	mov %rax, %rdi
.Lfive_saved:
	pop %rcx
	iretq
.Lby_di:
	pushq 8(%rdi)
	mov %rsp, %r10
.Lby_r10:
	mov %r10, %rdx
.Lby_dx:
	mov %rsi, %rcx
.Lby_sp:
	mov 8(%rsp), %rsp
	pop %rcx
	sysretq

# the distance is counted from what a cell of the stack holds
	.section .indirect,"ax",@progbits
.Lcell:	mov (%rsp), %rdx
.Lcell_further:
	nop
	jmp g

# a stack as a function's, for code no symbol names
	.section .function,"ax",@progbits
.Las_function:
	push %rbx
	pop %rbx
	jmp h

# the state is kept, the stack pointer goes elsewhere, the state is taken back
	.section .saved,"ax",@progbits
	.type saved, @function
saved:	push %r12
.Lkeep:	mov %rsi, %rsp
.Lback:	pop %r12
	ret
	.size saved, . - saved

# two words about one place: the later counts
	.section .twice,"ax",@progbits
.Lboth:	push %rcx
	nop
	jmp k

# a kept state is taken back where no path comes
	.section .saved_not_reached,"ax",@progbits
	.type kept_for_later, @function
kept_for_later:
	push %r13
.Lkeep_far:
	pop %r13
	ret
.Lback_far:
	pop %r13
	ret
	.size kept_for_later, . - kept_for_later

# a system call between a state kept and taken back; behind the function one where nothing is known, then a call's frame up to a far return
	.section .system,"ax",@progbits
	.type system, @function
system:	push %rbx
.Lkeep_system:
	syscall
.Lback_system:
	pop %rbx
	ret
	.size system, . - system
.Lunknown_system:
	syscall
.Lframe_again:
	lretq

# a call to a label within the function, so remarked, leaves 8 bytes more on the stack there than before it, till the code drops them; nobody comes to the byte behind it
	.section .within,"ax",@progbits
	.type within, @function
within:	push %rbx
.Lnear_call:
	call .Lnear
	nop
.Lnear:	mov %edi, %ebx
	add $8, %rsp
	mov %ebx, %eax
	pop %rbx
	ret
	.size within, . - within

# a branch to the one-byte trap D6, over a jump out: the byte before the trap has nothing
	.section .trapped,"ax",@progbits
.Lchecked:
	cmp %rsi, %rdi
	jne .Ltrap
	jmp g
	int3
.Ltrap:	.byte 0xd6

# two states kept one after the other, each taken back as it was
	.section .saved_twice,"ax",@progbits
	.type saved_twice, @function
saved_twice:
	push %rbx
.Lkeep_one:
	mov %rdi, %rsp
.Lback_one:
	push %rbp
.Lkeep_two:
	mov %rsi, %rsp
.Lback_two:
	pop %rbp
	pop %rbx
	ret
	.size saved_twice, . - saved_twice

	STACK .Lunknown 0
	STACK .Loutermost 1
	STACK .Lall_saved 3 .Lsp 0 1
	STACK .Lfive_saved 4 .Lsp 8
	STACK .Lby_di 3 .Ldi 16 1
	STACK .Lby_r10 3 .Lr10
	STACK .Lby_dx 4 .Ldx
	STACK .Lby_sp 2 .Lsp 24 1
	STACK .Lcell 3 .Lsp_cell 0 1
	STACK .Lcell_further 3 .Lsp_cell 16
	STACK .Las_function 5 .Lsp 8
	STACK .Lkeep 6
	STACK .Lback 7
	STACK .Lboth 3 .Lsp 0 1
	STACK .Lboth 3 .Lsp 8 1
	STACK .Lkeep_far 6
	STACK .Lback_far 7
	STACK .Lkeep_system 6
	STACK .Lback_system 7
	STACK .Lunknown_system 0
	STACK .Lframe_again 2 .Lsp 8
	STACK .Lchecked 2 .Lsp 8
	STACK .Lkeep_one 6
	STACK .Lback_one 7
	STACK .Lkeep_two 6
	STACK .Lback_two 7

# the call within its own function
	.section .discard.annotate_insn,"M",@progbits,8
	.long .Lnear_call - ., 7
