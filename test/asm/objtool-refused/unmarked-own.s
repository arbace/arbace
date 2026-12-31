# (guard-ways-1231) the same by a lea to a local function of its section, whose distance the assembler wrote: no relocation says so
# objtool: --ibt --link --refuse-bare
# rule: unmarked-own
# refused: the address of .text+0, where no endbr64 stands, is taken at .text+2
	.text
	.type held,@function
held:	nop
	ret
	.size held,.-held
	.type use,@function
use:	lea held(%rip),%rax
	ret
	.size use,.-use
