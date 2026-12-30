// What a build does to a linked file after the link: a table of places and handlers out of its order, with the word that says so; words the loader
// relocates, of them one by a name; sections that go, a debugging one among them, and names that go with a pattern
	.text
	.globl _start, spare_one, held
_start:	nop
1:	ldr	x0, [x1]
2:	ldr	x2, [x3]
3:	ret
8:	mov	x0, #-1
	ret
9:	mov	x0, #-2
	ret
spare_two:	ret
	.section __ex_table,"a"
	.balign 4
	.long 3b - ., 9b - .
	.short 2, 0x61
	.long 1b - ., 8b - .
	.short 3, 0x25
	.long 2b - ., 9b - .
	.short 1, 0
	.data
	.balign 8
spare_one:	.quad _start
held:	.quad spare_one + 8, elsewhere
	.globl main_extable_sort_needed
	.type	main_extable_sort_needed, %object
	.size	main_extable_sort_needed, 4
main_extable_sort_needed:	.word 1
	.byte 7
	.weak elsewhere
	.section .about,"a"
	.asciz "told"
	.section .words
	.asciz "of no use when it runs"
about_words:
	.section .debug_none
	.asciz "for a debugger"
	.section .left
	.asciz "stays"
	.bss
	.globl room
room:	.skip 40
