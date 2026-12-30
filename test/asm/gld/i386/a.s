# i386: addends in their places, fields of one and two bytes, code's gaps, relocations kept, sections the script doesn't name
	.code32
	.text
	.globl _start
_start:	call there
	movl $str, %eax
	movl far+4, %eax
	.word far - 2
	.word low
	.byte low
	.word there - .
	jmp inner
inner:	ret
	.section .text32,"ax",@progbits
	.globl t32
	.balign 16
t32:	.long _start, seg
	.section .rodata.str1.1,"aMS",@progbits,1
	.string "one"
str:	.string "two"
	.data
	.globl far
far:	.long far, str, -3
	.section .notes_out,"",@progbits
	.long 1, there
	.section .comment,"MS",@progbits,1
	.string "same"
