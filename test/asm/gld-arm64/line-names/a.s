// Does -S take every section whose name begins with .line, one in memory too, and the names in it?
	.text
	nop
	.section .line, "", %progbits
	.byte	1
	.section .lined, "", %progbits
	.globl	inside
inside:	.byte	2
	.section .line_loaded, "a", %progbits
	.byte	3
	.section .online, "", %progbits
	.byte	4
