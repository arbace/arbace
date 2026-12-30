# Which code the unwinder's rows speak of, and with which stack (doc/asm/KERNEL-OBJTOOL-SURVEY.md §6.1): every path from a function's first instruction, by branches, tables and
# calls that come back or don't. Each function asks one thing, said above it; what other sections say of the code stands at the end. What lies between two
# functions is padding, with a row of nothing. Arbace's own, EPL-1.0.
# objtool: --orc

	.text
# a return in the middle ends one path alone: behind it stands a loop that RCX counts, with the stack of the branch
	.balign 16
	.type branches, @function
branches:
	push %rbx
	cmp %esi, %edi
	jg .Lcount
	pop %rbx
	ret
.Lcount:
	mov %edi, %ecx
	jrcxz .Lnone
.Lagain:
	add %rcx, %rax
	loop .Lagain
.Lnone:	pop %rbx
	jmp g
	.size branches, . - branches

# a branch into the function's cold part, in another section, which begins with the branch's stack
	.balign 16
	.type to_cold, @function
to_cold:
	push %rbp
	test %edi, %edi
	js to_cold.cold
	pop %rbp
	ret
	.size to_cold, . - to_cold
	.section .text.unlikely,"ax",@progbits
	.type to_cold.cold, @function
to_cold.cold:
	call h
	pop %rbp
	ret
	.size to_cold.cold, . - to_cold.cold
	.text

# a call that is the last instruction, of a name known not to come back: the function doesn't run on into the next
	.balign 16
	.type ends, @function
ends:
	push %r12
	call panic
	.size ends, . - ends

# the same, known by what the called function holds
	.balign 16
	.type ends_so, @function
ends_so:
	push %r12
	call ends
	.size ends_so, . - ends_so

# what stands behind such a call is reached by nobody
	.balign 16
	.type after_ends, @function
after_ends:
	push %r13
	call ends_so
	pop %r13
	ret
	.size after_ends, . - after_ends

# a jump out counts as a return, even one to a function that never does: the caller goes on
	.balign 16
	.type tail_of_ends, @function
tail_of_ends:
	jmp ends
	.size tail_of_ends, . - tail_of_ends
	.balign 16
	.type after_tail, @function
after_tail:
	push %r13
	call tail_of_ends
	pop %r13
	ret
	.size after_tail, . - after_tail

# a return no path comes to counts too: the caller goes on
	.balign 16
	.type dead_return, @function
dead_return:
	ud2
	ret
	.size dead_return, . - dead_return
	.balign 16
	.type after_dead_return, @function
after_dead_return:
	push %r14
	call dead_return
	pop %r14
	ret
	.size after_dead_return, . - after_dead_return

# another object may give a weak function's body, so a call of one comes back whatever stands here
	.balign 16
	.weak weak_ends
	.type weak_ends, @function
weak_ends:
	ud2
	.size weak_ends, . - weak_ends
	.balign 16
	.type after_weak, @function
after_weak:
	push %r14
	call weak_ends
	pop %r14
	ret
	.size after_weak, . - after_weak

# a loop that nothing leaves is no fault
	.balign 16
	.type spins, @function
spins:
	push %rbx
.Lturn:	pause
	jmp .Lturn
	.size spins, . - spins

# a breakpoint and a halt go on, a trap only where a remark says so; the last one ends the path
	.balign 16
	.type traps, @function
traps:
	push %rbx
	int3
	hlt
.Lgoes_on:
	ud2
	pop %rbx
	ud2
	.size traps, . - traps

# the same remark on a call that wouldn't come back
	.balign 16
	.type comes_back_all_the_same, @function
comes_back_all_the_same:
	push %rbx
.Lcomes_back:
	call panic
	pop %rbx
	ret
	.size comes_back_all_the_same, . - comes_back_all_the_same

# a trap and three letters are a prefix of what follows: no path ends there, and a push behind one moves the stack
	.balign 16
	.type asks_the_hypervisor, @function
asks_the_hypervisor:
	ud2
	.ascii "xen"
	rdtsc
	ud2
	.ascii "kvm"
	push %rax
	call g
	pop %rdx
	ret
	.size asks_the_hypervisor, . - asks_the_hypervisor

# a jump through a table: to two places here, to a third that jumps back, into another function's cold part, and out
	.balign 16
	.type table_of_places, @function
table_of_places:
	push %rbp
.Lchoose:
	cmp $4, %rdi
	ja .Lother
	jmp *places(,%rdi,8)
.Lfirst:
	call g
.Lother:
	pop %rbp
	ret
.Lthird:
	mov %rsi, %rdi
	jmp .Lchoose
.Lsecond:
	mov $2, %eax
	pop %rbp
	ret
	.size table_of_places, . - table_of_places

# the same with the table's word in a register, and an instruction before the jump
	.balign 16
	.type table_loaded, @function
table_loaded:
	push %r12
	mov more_places(,%rdi,8), %rdx
	mov %esi, %r12d
	jmp *%rdx
.Lone:	call h
.Ltwo:	mov %r12d, %eax
	pop %r12
	ret
	.size table_loaded, . - table_loaded

# neither of the two is taken for a function that never returns
	.balign 16
	.type calls_table, @function
calls_table:
	push %rbx
	call table_of_places
	call table_loaded
	pop %rbx
	ret
	.size calls_table, . - calls_table

# an instruction that may fault goes on at its handler, with the stack it had
	.balign 16
	.type fixed_up, @function
fixed_up:
	push %rbx
.Lfaults:
	mov (%rdi), %rax
	pop %rbx
	ret
.Lhandler:
	mov $-1, %rax
	pop %rbx
	ret
	.size fixed_up, . - fixed_up

# a no-op that may become a jump, and a jump that may become a no-op: both places and what stands right behind the jump are reached
	.balign 16
	.type labelled, @function
labelled:
	push %r15
.Lquiet:
	.nops 5
	call g
.Lloud:	jmp .Lto_here
	call h
.Lto_here:
	pop %r15
	ret
.Lor_here:
	xor %eax, %eax
	pop %r15
	ret
	.size labelled, . - labelled

# a function on the list of those not to be followed may do anything to its stack
	.balign 16
	.type not_judged, @function
not_judged:
	push %rax
	lea 64(%rdi), %rsp
	call g
	ret
	.size not_judged, . - not_judged

# code under a plain label, and under a function's name without a size, is nobody's
	.balign 16
no_function:
	push %rbx
	pop %rbx
	ret
	.balign 16
	.type no_size, @function
no_size:
	push %rbx
	pop %rbx
	ret

# a call of a global name in the caller's own middle, with no remark: an ordinary call
	.section .inner,"ax",@progbits
	.type calls_inner, @function
calls_inner:
	push %rbx
	call inner_name
	.globl inner_name
inner_name:
	pop %rbx
	ret
	.size calls_inner, . - calls_inner

# a section of code without a function has no row at all
	.section .nothing,"ax",@progbits
	push %rcx
	pop %rcx
	ret

# padding before a function that is a symbol of its own: one row over it, then the function's
	.section .padded,"ax",@progbits
	.type __pfx_padded, @function
__pfx_padded:
	.nops 16
	.size __pfx_padded, . - __pfx_padded
	.type padded, @function
padded:
	push %rbx
	call g
	pop %rbx
	ret
	.size padded, . - padded

	.section .rodata,"a",@progbits
	.balign 8
places:	.quad .Lfirst, .Lsecond, .Lthird, to_cold.cold, k
more_places:
	.quad .Lone, .Ltwo

	.section __ex_table,"a",@progbits
	.balign 4
.Lfaulty:
	.long .Lfaults - .Lfaulty, .Lhandler - .Lfaulty - 4, 1

	.section __jump_table,"aw",@progbits
	.balign 8
.Lswitched:	# each distance counted from the table's start, less where its field stands
	.long .Lquiet - .Lswitched, .Lor_here - .Lswitched - 4
	.quad key - .Lswitched - 8
	.long .Lloud - .Lswitched - 16, .Lto_here - .Lswitched - 20
	.quad key - .Lswitched - 24

	.data
	.balign 8
key:	.quad 0

	.section .discard.func_stack_frame_non_standard,"a",@progbits
	.quad not_judged

# the trap and the call behind which it goes on
	.section .discard.annotate_insn,"M",@progbits,8
	.long .Lgoes_on - ., 8
	.long .Lcomes_back - ., 8
