# (kbtf-1226) an indirect call through no thunk, after one that is marked as safe
# objtool: --retpoline --rethunk --link --refuse-bare
# rule: bare
# refused: an indirect branch through no thunk at .text+4
	.text
0:	call *%rax
1:	jmp 2f
2:	call *8(%rbx)
	jmp __x86_return_thunk
	.section .discard.annotate_insn,"M",@progbits,8
	.long 0b-., 2
