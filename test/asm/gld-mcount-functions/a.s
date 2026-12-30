# the tracer's table among functions: entries in one, at one's end, before the first, in code that no symbol names (`dead`, what a replaced weak function leaves), in a symbol
# without a size, in data; functions by a type and by none, local, weak
	.text
	.globl _start
	.type _start, @function
_start:	.fill 16, 1, 0x90
	.size _start, 16
	.type loc, @function
loc:	.fill 16, 1, 0x90
	.size loc, 16
dead:	.fill 16, 1, 0x90
	.weak weak
	.type weak, @function
weak:	.fill 16, 1, 0x90
	.size weak, 16
	.weak spare
	.type spare, @object
spare:	.fill 16, 1, 0x90
	.size spare, 16
	.globl untyped
untyped: .fill 16, 1, 0x90
	.size untyped, 16
	.globl unsized
	.type unsized, @function
unsized: .fill 16, 1, 0x90
	.section .rodata, "a", @progbits
	.globl told
	.type told, @object
told:	.fill 16, 1, 0
	.size told, 16
	.section .init.data, "a", @progbits
	.balign 8
	.globl __start_mcount_loc, __stop_mcount_loc
__start_mcount_loc:
	.quad dead, unsized, untyped + 4, untyped + 16, told, spare, weak + 15, weak, loc + 4, loc + 16, dead + 15, _start - 1, _start, _start + 4
__stop_mcount_loc:
# what the kernel's tool asks for besides
	.data
	.globl main_extable_sort_needed
	.type main_extable_sort_needed, @object
main_extable_sort_needed: .long 1
	.size main_extable_sort_needed, 4
	.section __ex_table, "a", @progbits
	.balign 4
	.globl __start___ex_table, __stop___ex_table
__start___ex_table: .long _start - ., loc - ., 0
__stop___ex_table:
	.section .orc_unwind_ip, "a", @progbits
	.balign 4
	.globl __start_orc_unwind_ip, __stop_orc_unwind_ip, __start_orc_unwind, __stop_orc_unwind
__start_orc_unwind_ip: .long _start - ., loc - .
__stop_orc_unwind_ip:
	.section .orc_unwind, "a", @progbits
__start_orc_unwind: .byte 1, 0, 0, 0, 5, 0, 2, 0, 0, 0, 5, 0
__stop_orc_unwind:
