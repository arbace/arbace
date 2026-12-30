# (kbtf-1226) a bare return in a module's .init.text; in a program's it is no reason (the case beside it in gas_check.ae)
# objtool: --rethunk --module --refuse-bare
# rule: bare
# refused: a bare return at .init.text+0
	.text
	jmp __x86_return_thunk
	.section .init.text,"ax"
	ret
