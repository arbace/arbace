# Its own idea of where a section begins. Our own, for gld-check.
	.globl __start_own
	.section .refs,"aw"
__start_own:
	.quad 0
