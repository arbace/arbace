# (korc-1226) the unwinder's tables out of their order, as a link of several sections leaves them: a row's place as a distance from
# its word, its six bytes at the same rank in the other table; at one place the row of zeroes, where a section's code ended, goes first
	.text
	.globl _start, _stext, _etext
_stext:
_start:	.nops 8
	.nops 8
	.nops 8
	.nops 8
_etext:
	.macro ROW at sp reg
	.section .orc_unwind_ip,"a",@progbits
	.long _start + \at - .
	.section .orc_unwind,"a",@progbits
	.short \sp, 0, \reg
	.endm
	ROW 16 8 0x203
	ROW 17 16 0x203
	ROW 24 0 0
	ROW 0 8 0x203
	ROW 9 24 0x204
	ROW 16 0 0
	ROW 24 8 0x203
	ROW 25, -48, 0x208
	ROW 32 0 0
	.section .orc_header,"a",@progbits
	.skip 20
	.section __ex_table,"a",@progbits
	.balign 4
	.long _start + 9 - ., _start + 16 - ., 7
	.long _start + 1 - ., _start + 17 - ., 5
	.data
	.globl main_extable_sort_needed
main_extable_sort_needed:	.long 1
