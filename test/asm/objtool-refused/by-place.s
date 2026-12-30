# (kernel-objtool-read-1226) the call's relocation names its section, not the local trampoline
# objtool: --static-call
# rule: by-place
# refused: a branch to the local __SCT__a at .init.text+0
	.section .static_call.text,"ax"
	nop
	.type __SCT__a,@function
__SCT__a: jmp def
	.data
	.globl __SCK__a
__SCK__a: .quad 0
	.section .init.text,"ax"
	call __SCT__a
