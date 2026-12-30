# mergeable sections: equal strings and ends of strings, equal constants, references by symbol and by section
	.section .rodata.str1.1,"aMS",@progbits,1
.LC0:	.string "tail"
.LC1:	.string "a long tail"
one:	.string "one"
.LC2:	.string ""
	.section .rodata.cst16,"aM",@progbits,16
	.balign 16
.Lk0:	.quad 1, 2
k1:	.quad 3, 4
	.section .odd,"aM",@progbits,24
	.balign 16
.Lodd:	.quad 1, 2, 3
	.text
	.globl _start
_start:	lea .LC0(%rip), %rax
	lea .LC1(%rip), %rax
	lea one(%rip), %rax
	lea .Lk0(%rip), %rax
	lea k1+8(%rip), %rax
	lea .Lodd(%rip), %rax
	.data
	.quad .LC0, .LC1 + 2, one, .LC2, .Lk0, k1 + 8, .Lodd
	.section .comment,"MS",@progbits,1
	.string "made by hand"
