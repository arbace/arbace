# names of three versions, some of none and two kept to itself, a local pattern that fits a name of nobody's too; those of two other libraries, by their versions
	.text
	.irp n, one, two, two_more, within, bare, three
	.globl \n
	.type \n,@function
\n:	call given@PLT
	call within@PLT
	call one@PLT
	ret
	.size \n,.-\n
	.endr
	call given_new@PLT
	call given_plain@PLT
	call unknown@PLT
	movq given_word@GOTPCREL(%rip),%rax
	movq within_word@GOTPCREL(%rip),%rax
	.data
	.globl within_word
	.type within_word,@object
	.p2align 3
within_word: .quad within, one, bare, within_word
	.size within_word,32
