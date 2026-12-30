# (kasm-1226) the relocation of a branch, by what its symbol is in the end: a call, a jump and a conditional jump from another section to
# a symbol of each kind, and to the kinds within the section
	.macro branches s
	call \s
	jmp \s
	jne \s
	call \s+4
	.endm
	.section .from,"ax"
	branches undefined
	branches weak_undefined
	branches weak_defined
	branches global
	branches hidden
	branches local
	branches later_local
	branches later_global
	branches later_weak
	branches named_function
	branches alias
	branches weak_alias
	branches .Lplace
	.weak weak_undefined
	.text
	.weak weak_defined
weak_defined: ret
	.globl global
global:	ret
	.globl hidden
	.hidden hidden
hidden:	ret
local:	ret
	.type named_function,@function
named_function: ret
	.size named_function,.-named_function
.Lplace: ret
later_local: ret
later_global: ret
later_weak: ret
	branches undefined
	branches weak_undefined
	branches weak_defined
	branches global
	branches hidden
	branches local
	branches later_local
	branches later_global
	branches later_weak
	branches alias
	branches weak_alias
	branches .Lplace
	.globl later_global
	.weak later_weak
	.set alias,local
	.weak weak_alias
	.set weak_alias,local
	.data
	.type later_data,@object
later_data: .long 0
	.text
	branches later_data
	branches common
	branches local_common
	.globl later_data
	.comm common,4
	.local local_common
	.comm local_common,4
