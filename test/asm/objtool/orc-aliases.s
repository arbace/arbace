# (korc-1226) a function with two names at one place, one of them weak: its cold part is named by either; a call by the weak name comes
# back, whatever stands there, one by the other does not
# objtool: --orc
	.text
	.macro ALIASES weak strong
	.p2align 4
	.type \strong,@function
	.type \weak,@function
	.weak \weak
	.globl \strong
	.set \weak,\strong
	.endm
	ALIASES a_weak z_strong
z_strong:
	push %rbx
	jne z_strong.cold
	pop %rbx
	ret
	.size z_strong,.-z_strong
	.size a_weak,.-z_strong
	ALIASES z_weak a_strong
a_strong:
	push %rbx
	jne a_strong.cold
	pop %rbx
	ret
	.size a_strong,.-a_strong
	.size z_weak,.-a_strong
	ALIASES b_weak y_ends
y_ends:	push %rbx
	ud2
	.size y_ends,.-y_ends
	.size b_weak,.-y_ends
	ALIASES y_weak b_ends
b_ends:	push %rbx
	ud2
	.size b_ends,.-b_ends
	.size y_weak,.-b_ends
	.irp n,b_weak,y_ends,y_weak,b_ends
	.p2align 4
	.type calls_\n,@function
calls_\n:
	push %rcx
	call \n
	pop %rcx
	ret
	.size calls_\n,.-calls_\n
	.endr
	# two names, neither weak, one of them of a function that is known not to come back
	.p2align 4
	.type do_exit,@function
	.type a_exit,@function
	.globl do_exit, a_exit
	.set a_exit,do_exit
do_exit:
	ret
	.size do_exit,.-do_exit
	.size a_exit,.-do_exit
	.irp n,a_exit,do_exit
	.p2align 4
	.type calls_\n,@function
calls_\n:
	push %rcx
	call \n
	pop %rcx
	ret
	.size calls_\n,.-calls_\n
	.endr
	.section .text.unlikely,"ax",@progbits
	.irp n,z_strong,a_strong
	.type \n\().cold,@function
\n\().cold:
	push %rdx
	pop %rdx
	pop %rbx
	ret
	.size \n\().cold,.-\n\().cold
	.endr
