/* Debugging information that speaks only of what goes. */
	.section unwanted, "a"
near:	.long 1
	.globl far
far:	.long 2
	.section .debug_info, ""
	.quad near, far
