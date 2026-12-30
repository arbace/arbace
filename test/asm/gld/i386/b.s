	.code32
	.text
	nop
	.balign 32
	.globl there
there:	ret
	.section .bss,"aw",@nobits
	.zero 5
	.section .after,"a",@progbits
	.long 9
	.section .comment,"MS",@progbits,1
	.string "same"
	.string "other"
	.section .notes_two,"",@progbits
	.byte 2
	.section .notes_out,"",@progbits
	.byte 3
