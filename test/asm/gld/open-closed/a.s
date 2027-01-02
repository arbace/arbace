# a library of our own, compiled as -fPIC has it: names a program may replace, hidden and protected ones, and those of another library
	.text
	.globl first
	.type first, @function
first:
	.cfi_startproc
	pushq %rbx
	.cfi_def_cfa_offset 16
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
	leaq hidden_word(%rip), %r11
	popq %rbx
	ret
	.cfi_endproc
	.size first, .-first
	.globl second
	.type second, @function
second:
	.cfi_startproc
	.reloc .+2, R_X86_64_GOTPCRELX, inside-4
	call *0(%rip)
	.reloc .+2, R_X86_64_GOTPCRELX, first-4
	call *0(%rip)
	.reloc .+2, R_X86_64_GOTPCRELX, inside-4
	jmp *0(%rip)
	.cfi_endproc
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
	# branches tracked: said here, not by quiet_b.s, so ld leaves the note out
	.section .note.gnu.property, "a", @note
	.balign 8
	.long 4, 16, 5
	.asciz "GNU"
	.long 0xc0000002, 4, 3, 0
	# a common symbol: behind both objects' .bss
	.comm pool, 40, 32
	.hidden pool
	.text
	leaq pool(%rip), %rax
