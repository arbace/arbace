# (kobjtool-1226) the places of calls and returns through the compiler's thunks, of other calls, the functions whose
# address nothing takes, the marked jumps of a jump table
# objtool: --hacks=jump_label --hacks=noinstr --hacks=skylake --ibt --retpoline --rethunk --static-call --link
	.section .discard.addressable,"aw"
	.quad __SCK__a
	.text
	.macro fn n,b=.globl
	\b \n
	.type \n,@function
\n:	endbr64
	call within
	jmp __x86_return_thunk
	.size \n,.-\n
	.endm
	fn unnamed
	fn local,.local
	fn weak,.weak
	fn load
	fn store
	fn compared
	fn through
	fn jumped
	fn absolute
	fn data
	fn exported
	fn discarded
	fn kept
	fn bug
	.type one,@function
	.type two,@function
	.globl one,two
one:
two:	nop
	endbr64
	call __pi___x86_indirect_thunk_rax
	call __x86_indirect_thunk_rcx
	.byte 0x2e
	call __x86_indirect_thunk_r11
	jne __x86_indirect_thunk_rdx
	call __pi_other
	call __SCT__a
	call __x86_return_thunk
	call srso_safe_ret
	call srso_alias_safe_ret
	call retbleed_return_thunk
	call __pi_srso_safe_ret
	call srso_return_thunk
	jne __x86_return_thunk
	jmp __pi___x86_return_thunk
	.size one,.-one
	.size two,.-two
	.type within,@function
within:	mov load(%rip),%rax
	movq $0,store(%rip)
	movq $absolute,8(%rax)
	cmpb $0,compared+1(%rip)
	call *through(%rip)
	jmp jumped+4
	.size within,.-within
	.type marked,@function
marked:	jmp 1f
	.skip 200,0x90
1:	jmp 2f
	nop
2:	jmp 3f
	nop
3:	call 4f
4:	pop %rax
	jmp __SCT__a
	.size marked,.-marked
	.section .discard.annotate_insn,"M",@progbits,8
	.long 3b-., 7
	.long one-., 2
	.section __jump_table,"aw"
	.long marked-., 1b-.
	.quad key+2-.
	.long 1b-., 2b-.
	.quad key+3-.
	.long 2b-., 3b-.
	.quad key+1-.
	.data
	.quad data
	.section .export_symbol,"a"
	.quad exported
	.section .discard.x,"a"
	.quad discarded
	.section .discard.ibt_endbr_noseal,"a"
	.quad kept
	.section __bug_table,"aw"
	.quad bug
	.section .init.text,"ax"
	.type start,@function
start:	endbr64
	call within
	call __x86_indirect_thunk_rax
	jmp __x86_return_thunk
	.size start,.-start
# (functions the assembler knows the distance of: only a 64-bit lea takes one's address)
	.section .text.near,"ax"
	.macro near n
	.type \n,@function
\n:	endbr64
	ret
	.size \n,.-\n
	.endm
	near by_lea
	near by_lea_eip
	near by_lea32
	near by_load
	near by_compare
	near by_call
	near by_call_through
	near by_debug
	.globl untyped
untyped: endbr64
	leaq by_lea(%rip),%rdi
	leaq by_lea_eip(%eip),%rdi
	leal by_lea32(%rip),%eax
	movq by_load(%rip),%rax
	cmpl $1,by_compare(%rip)
	call by_call
	call *by_call_through(%rip)
	.section .debug_own,""
	.quad by_debug
