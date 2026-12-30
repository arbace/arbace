/* Debugging information that speaks of what stays and what goes. */
	.section unwanted, "a"
near:	.long 1
	.globl far
far:	.long 2
	.text
stays:	nop
	.section .debug_info, ""
	.quad stays, near, far, near + 4
	.long 0x77777777
	.section .debug_ranges, ""
	.quad far, stays, near
