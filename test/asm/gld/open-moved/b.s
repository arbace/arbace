	.data
	.p2align 3
	.quad other_compared, other_word + 8, other_taken, own_word, of_program
	.globl own_word
	.type own_word, @object
own_word: .quad 7
	.size own_word, 8
	.section .tdata, "awT", @progbits
	.p2align 3
	.globl own_thread
	.type own_thread, @object
own_thread: .quad 11
	.size own_thread, 8
	.section .init_array, "aw"
	.quad of_program
	.bss
	.globl own_room
	.type own_room, @object
own_room: .zero 24
	.size own_room, 24
	.section .rodata, "a"
	.quad 9
