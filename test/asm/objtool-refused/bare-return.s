# (kbtf-1226) a return through no thunk; the option for indirect branches is not asked for, so the jump before it is not the reason
# objtool: --rethunk --refuse-bare
# rule: bare
# refused: a bare return at .text+2
	.text
	jmp *%rax
	ret
	jmp __x86_return_thunk
