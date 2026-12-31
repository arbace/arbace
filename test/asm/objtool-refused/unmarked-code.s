# (guard-ways-1231) code that has the address of a function without endbr64, behind a call of it
# objtool: --ibt --link --refuse-bare
# rule: unmarked
# refused: the address of .text+0, where no endbr64 stands, is taken at .text.use+5
	.text
	.globl held
	.type held,@function
held:	nop
	ret
	.size held,.-held
	.section .text.use,"ax"
	.type use,@function
use:	call held
	movq $held,8(%rdi)
	ret
	.size use,.-use
