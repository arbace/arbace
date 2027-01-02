	.text
	.globl _start
_start:
	movq inside_there@GOTPCREL(%rip), %rax
	.hidden inside_there
