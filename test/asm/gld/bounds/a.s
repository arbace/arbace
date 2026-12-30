# The two ends ld gives a section whose name is an identifier of C's, to whom asks for them. Our own, for gld-check (EPL-1.0).
	.globl _start
	.weak __start_hooks, __stop_hooks, __stop_tail, __start_nothing, __start_unasked, __stop_dotted
	.hidden __stop_hooks
	.text
_start:	ret
	.section hooks,"aw"
	.quad 1, 2, 3
	.section tail,"a"
	.byte 1
	.section .dotted,"a"
	.byte 2
	.section taken,"a"
	.byte 3, 4
	.section own,"a"
	.byte 5
	.section .refs,"aw"
	.quad __start_hooks, __stop_hooks, __stop_tail - 1, __start_nothing, __stop_dotted
	.quad __stop_hooks - 8, __start_taken, __stop_taken, __start_own
