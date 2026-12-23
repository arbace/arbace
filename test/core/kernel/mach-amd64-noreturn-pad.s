# amd64 on the flat dialect (doc/core/SPEC.md §47.11; CRS23 mach-real-arm64, from a073's reading, its rd-x-pad): clang's noreturn call at
# f's end (Lua's luaG_errormsg), then .p2align 4, 0x90 before g, which stores r11 (undefined at entry): the call is at f's end, the nops
# padding (flat.ae's padding?), never a fall into g (the control :padding-unskipped: refused). Linux: 7.
# exit: 7
	.text
	.globl	_start
	.type	_start,@function
_start:	call	f
	movl	$1, %edi
	movl	$60, %eax
	syscall
	.globl	f
	.type	f,@function
f:	pushq	%rbp
	movl	$7, %edi
	call	leave
	.p2align 4, 0x90
	.globl	g
	.type	g,@function
g:	movq	%r11, -8(%rsp)
	ret
	.globl	leave
	.type	leave,@function
leave:	movl	$60, %eax
	testl	%eax, %eax
	je	1f
	syscall
1:	ret
