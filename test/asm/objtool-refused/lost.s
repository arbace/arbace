# (kernel-objtool-read-1226) a jump to the return thunk after bytes that are no instruction, which swallow its first: in no table
# objtool: --rethunk
# rule: lost
# refused: a branch to __x86_return_thunk at .text+
	.text
	.type f,@function
f:	call g
	.byte 0x66
	jmp __x86_return_thunk
	.size f,.-f
