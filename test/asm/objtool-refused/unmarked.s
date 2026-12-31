# (guard-ways-1231) a table that has the address of a function without endbr64, behind what is no reason: a place with one, one marked as having none (1), a function's own places and its
# .cold part's, an end that is no instruction, the number in one, and the tables that name places and take no address
# objtool: --ibt --link --refuse-bare
# rule: unmarked
# refused: the address of .text+14, where no endbr64 stands, is taken at .rodata+32
	.text
	.type marked,@function
marked:	endbr64
	mov $0x12345678,%eax
	ret
	.size marked,.-marked
	.type start,@function
start:	nop
	ret
	.size start,.-start
	.type turn,@function
turn:	xor %eax,%eax
1:	mov $1b,%rcx
	mov $turn.cold,%rdx
	ret
	.size turn,.-turn
	.section .text.unlikely,"ax"
	.type turn.cold,@function
turn.cold: mov $turn,%rax
	mov $end,%rdx
	ret
	.size turn.cold,.-turn.cold
	.section .text.last,"ax"
	nop
end:
	.section .rodata,"a"
	.quad marked,start,end,marked+7,turn+2
	.section _kprobe_blacklist,"aw"
	.quad turn
	.section _error_injection_whitelist,"aw"
	.quad turn
	.section .debug_places
	.quad turn
	.section .discard.annotate_insn,"M",@progbits,8
	.long start-., 1
