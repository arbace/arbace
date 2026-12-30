# (kernel-objtool-read-1226) a function named after bytes that are no instruction (.byte 6) is taken: a seal on it would be fatal
# objtool: --ibt --link
# rule: unread
# sealed: free
	.text
	.macro fn n
	.globl \n
	.type \n,@function
\n:	endbr64
	ret
	.size \n,.-\n
	.endm
	fn named
	fn free
	.section .text.data,"ax"
	.byte 6
	.long named-.-4
