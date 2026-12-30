# (kernel-objtool-read-1226) the assembler resolved the jump: no relocation at all
# objtool: --rethunk
# rule: by-place
# refused: a branch to the local __x86_return_thunk at .text+
	.text
	.type __x86_return_thunk,@function
__x86_return_thunk: ret
	int3
	.type f,@function
f:	jmp __x86_return_thunk
