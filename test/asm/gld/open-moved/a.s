# a program that moves that a loader starts: a library's functions called and asked for their address, its objects by the table and by their address (copies), names of its own the library asks for
	.text
	.globl _start
	.type _start, @function
_start:
	call other_call@PLT
	call other_both
	call other_call
	movq other_both@GOTPCREL(%rip), %rax
	call other_taken@PLT
	movq other_word(%rip), %rdx
	leaq other_name(%rip), %rsi
	movl other_fixed+8(%rip), %edi
	movq nobody@GOTPCREL(%rip), %r8
	movq other_word@GOTPCREL(%rip), %r8
	movq _start@GOTPCREL(%rip), %r8
	movq near_name@GOTPCREL(%rip), %r8
	movq own_word@GOTPCREL(%rip), %r9
	movq other_thread@GOTTPOFF(%rip), %r10
	movq own_thread@GOTTPOFF(%rip), %r11
	movq %fs:own_thread@TPOFF, %rbx
	call nobody@PLT
	hlt
	.size _start, .-_start
	.globl of_program
	.type of_program, @function
of_program:
	ret
	.size of_program, .-of_program
	.weak nobody
	# one in data alone is 0, the loader hears nothing of it; one that the table asks for too has a row for each word
	.weak alone, by_table
	.text
	movq by_table@GOTPCREL(%rip), %r9
	.data
	.quad alone + 8, by_table
	.long alone - .
