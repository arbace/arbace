# Code that may be replaced while the kernel starts (doc/asm/KERNEL-OBJTOOL-SURVEY.md §6.1): the unwinder's rows must be true of the original and of each replacement, whose own
# rows stand at their distance from the original's start. Each function asks one thing; the tables stand at the end, a line an alternative. What lies between two functions is padding,
# with a row of nothing. Arbace's own, EPL-1.0.
# objtool: --orc

# OTHER OLD NEW: a row of .altinstructions, 14 bytes: what stands from OLD to OLD_ may become what stands from NEW to NEW_, on a processor with the feature 1.
	.macro OTHER old new
	.long \old - .
	.long \new - ., 1
	.byte \old\()_ - \old, \new\()_ - \new
	.endm

	.text
# three alternatives one behind the other, the second's push within the original's call, the third with two replacements; past the fourth only the replaced code goes on
	.balign 16
	.type replaced, @function
replaced:
	push %r14
.Lcall:	call g
.Lcall_:
.Lpair:	call h
.Lpair_:
.Lcell:	call *through(%rip)
.Lcell_:
.Laway:	jmp.d32 .Lsecond
.Laway_:
	mov %eax, %r14d
	pop %r14
	ret
.Lsecond:
	pop %r14
	jmp k
	.size replaced, . - replaced

# a replacement that jumps, where the original is padding: the only way to the code behind the return
	.balign 16
	.type jumps, @function
jumps:
	push %r12
.Lroom:	.nops 5
.Lroom_:
	pop %r12
	ret
.Lfar:	mov $3, %eax
	pop %r12
	ret
	.size jumps, . - jumps

# an original that is not to be followed: its replacement's rows stand all the same
	.balign 16
	.type marked, @function
marked:
	push %r13
.Lskip:	.nops 5
.Lskip_:
	pop %r13
	ret
	.size marked, . - marked

# an original that jumps away: what stands behind it is reached by the replacement alone
	.balign 16
	.type only_replaced, @function
only_replaced:
	push %rbx
.Lover:	jmp .Lend
.Lover_:
	push %r15
	call g
	pop %r15
.Lend:	pop %rbx
	ret
	.size only_replaced, . - only_replaced

# an original not to be followed, whose instructions begin where the replacements' do: the two stacks at one place are no fault
	.balign 16
	.type marked_other_stacks, @function
marked_other_stacks:
	push %rbp
.Lfive:	nop
	nop
	nop
	nop
	nop
.Lfive_:
	pop %rbp
	ret
	.size marked_other_stacks, . - marked_other_stacks

# a replacement that jumps into the function's cold part, which begins with the stack of the jump
	.balign 16
	.type jumps_cold, @function
jumps_cold:
	push %r12
.Lgap:	.nops 5
.Lgap_:
	pop %r12
	ret
	.size jumps_cold, . - jumps_cold
	.section .text.unlikely,"ax",@progbits
	.type jumps_cold.cold, @function
jumps_cold.cold:
	call h
	pop %r12
	ret
	.size jumps_cold.cold, . - jumps_cold.cold
	.text

# a short replacement of a long original, most of which is padding it jumps over: the last rows stand within the padding
	.balign 16
	.type long, @function
long:
	push %rbx
.Lwide:	jmp .Lwide_
	.nops 27
.Lwide_:
	pop %rbx
	ret
	.size long, . - long

	.section .altinstr_replacement,"ax",@progbits
.Lcall2:	call k
.Lcall2_:
.Lpair2:	push %rdx
	pop %rdx
.Lpair2_:
.Lcell2:	call h
.Lcell2_:
.Lcell3:	cld
.Lcell3_:
.Laway2:
.Laway2_:
.Lroom2:	jmp .Lfar
.Lroom2_:
.Lskip2:	push %rsi
	pop %rsi
.Lskip2_:
.Lover2:	nop
.Lover2_:
.Lfive2:	mov $7, %eax
.Lfive2_:
.Lfive3:	nop
	push %rcx
	pop %rcx
.Lfive3_:
.Lgap2:	jmp jumps_cold.cold
.Lgap2_:
.Lwide2:	push %rdi
	push %rsi
	call g
	pop %rsi
	pop %rdi
.Lwide2_:

	.section .altinstructions,"aM",@progbits,14
	OTHER .Lcall .Lcall2
	OTHER .Lpair .Lpair2
	OTHER .Lcell .Lcell2
	OTHER .Lcell .Lcell3
	OTHER .Laway .Laway2
	OTHER .Lroom .Lroom2
	OTHER .Lskip .Lskip2
	OTHER .Lover .Lover2
	OTHER .Lfive .Lfive2
	OTHER .Lfive .Lfive3
	OTHER .Lgap .Lgap2
	OTHER .Lwide .Lwide2

# the two originals that are not to be followed
	.section .discard.annotate_insn,"M",@progbits,8
	.long .Lskip - ., 6
	.long .Lfive - ., 6
