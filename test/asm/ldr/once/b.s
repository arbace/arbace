	.section .modinfo,"a",@progbits
	.asciz "name=once"
	.section .gnu.linkonce.this_module,"aw",@progbits
	.balign 64
	.globl __this_module
__this_module:
	.zero 24
	.quad init
	.zero 32
	.bss
	.zero 4
	.section .note.GNU-stack,"",@progbits
