# Arbace's run test (asm-ordinary-1225): a symbol means the assignment in force where it is written, as gas and llvm-mc have it:
# a constant beside a label in a .rept, a label's alias called before and after its second assignment and before its first, an
# Intel operand of an .equiv; a table's sizes as .uleb128 of two labels; gas's alternate macros (local, &a in a string, %expr)
# exit: 33
# stdout: "10\n20\n30\n1\n1\n2\n1\n1000\n300\n7\nx y"
# with: lib/print.s
	.text
one:	mov	$1, %edi
	jmp	put_u64
two:	mov	$2, %edi
	jmp	put_u64

	.globl	_start
_start:
	and	$-16, %rsp
	.set	i, 0
	.rept	3
	mov	t+8*i(%rip), %rdi
	call	put_u64
	.set	i, i+1
	.endr
	call	fn
	.set	fn, one
	call	fn
	.set	fn, two
	call	fn
	.set	fn, one
	call	fn

	.equiv	thousand, 1000
	.intel_syntax noprefix
	mov	edi, thousand
	.att_syntax prefix
	call	put_u64

	movzbl	sizes(%rip), %edi	# 300 is 0xac 0x02
	movzbl	sizes+1(%rip), %eax
	and	$127, %edi
	shl	$7, %eax
	add	%eax, %edi
	call	put_u64

	.altmacro
	.macro	seven text, n
	local	l
	.data
m:	.ascii	"&text"
	.zero	n
l:	.byte	l-m-n
	.text
	movzbl	l(%rip), %edi
	.endm
	seven	<x y>, %(2*2)
	.noaltmacro
	add	$4, %edi
	call	put_u64

	lea	m(%rip), %rdi
	mov	$3, %esi
	call	put_str
	mov	$33, %edi
	jmp	sys_exit

	.section	.rodata
	.balign	8
t:	.quad	10, 20, 30
	.set	i, 100
sizes:	.uleb128 b-a
a:	.zero	300
b:
