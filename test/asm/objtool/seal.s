# (korc-1226, from kernel-objtool-read-1226's questions) which functions --ibt seals: not one without a size; one that a table names as a distance from its own
# base is sealed all the same (the relocation then means a place after its first instruction; the tool warns of it)
# objtool: --ibt --link
	.macro fn n
	.globl \n
	.type \n,@function
\n:	endbr64
	ret
	.size \n,.-\n
	.endm
	.text
	fn free
	.globl nosize
	.type nosize,@function
nosize:	endbr64
	ret
	fn by_push
	fn by_cmp
	fn by_base
	fn by_place
	fn by_extable
	fn by_note
	.section .text.use,"ax"
	.globl use
	.type use,@function
use:	push $by_push
	cmp $by_cmp,%rax
	ret
	.size use,.-use
	.section .rodata,"a"
base:	.long 0
	.long by_base-base
	.long by_place-.
	.section __ex_table,"a"
	.long by_extable-.,by_extable-.
	.long 0
	.section .note.x,"a"
	.quad by_note
