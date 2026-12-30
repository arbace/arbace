# the tracer's table: addresses out of their order, those of functions far apart, and data on both sides that must stay
	.text
	.globl _start
_start:	nop
f:	nop
g:	ret
	.data
	.quad 9, 1
	.section __mcount_loc,"a",@progbits
	.globl __start_mcount_loc, __stop_mcount_loc
__start_mcount_loc:
	.quad g, _start, f
	.section .far,"ax",@progbits
h:	ret
	.section __mcount_loc,"a",@progbits
	.quad h, _start + 1
__stop_mcount_loc:
	.section .after,"aw",@progbits
	.quad 7, 3
