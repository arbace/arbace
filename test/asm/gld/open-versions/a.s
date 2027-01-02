# more names of other libraries
	.text
	.globl uses
	.type uses,@function
uses:	call yet_another@PLT
	call given@PLT
	call another@PLT
	call given_new@PLT
	call given_plain@PLT
	movq given_word@GOTPCREL(%rip),%rax
	ret
	.size uses,.-uses
