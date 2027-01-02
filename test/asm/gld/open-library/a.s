# a library of our own, compiled as -fPIC has it: names a program may replace, hidden and protected ones, and those of another library
	.text
	.globl first
	.type first, @function
first:
	pushq %rbx
	call second@PLT
	call inside@PLT
	call guarded@PLT
	call other_call@PLT
	call other_both@PLT
	call perhaps@PLT
	movq shared_word@GOTPCREL(%rip), %rax
	movq guarded_word@GOTPCREL(%rip), %rcx
	movq hidden_word@GOTPCREL(%rip), %r9
	movq other_word@GOTPCREL(%rip), %rdx
	movq other_both@GOTPCREL(%rip), %rsi
	movq perhaps@GOTPCREL(%rip), %rdi
	movq nowhere@GOTPCREL(%rip), %r12
	movq _DYNAMIC@GOTPCREL(%rip), %r8
	addq hidden_word@GOTPCREL(%rip), %r10
	cmpq $0, perhaps@GOTPCREL(%rip)
	cmpq $0, hidden_word@GOTPCREL(%rip)
	leaq hidden_word(%rip), %r11
	popq %rbx
	ret
	.size first, .-first
	.globl second
	.type second, @function
second:
	.reloc .+2, R_X86_64_GOTPCRELX, inside-4
	call *0(%rip)
	.reloc .+2, R_X86_64_GOTPCRELX, first-4
	call *0(%rip)
	.reloc .+2, R_X86_64_GOTPCRELX, inside-4
	jmp *0(%rip)
	.size second, .-second
	.weak perhaps
	.weak nowhere
	.hidden nowhere
	.weak other_call
	.section .init_array, "aw"
	.quad starts
	.section .fini_array, "aw"
	.quad inside
	.text
	.type starts, @function
starts:
	ret
