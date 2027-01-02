# weak names that nobody defines, in a program at a fixed address: one whose address the code takes, and one that stands in data alone, are 0 for good and the loader hears nothing of them;
# one asked for by the table and one that is called go to the loader, and a word of theirs in the data stays 0, with an empty row for it
	.text
	.globl _start
_start:
	call other_way@PLT
	movl $taken, %eax
	leaq taken(%rip), %rcx
	movl taken(%rip), %edx
	movq taken@GOTPCREL(%rip), %rsi
	cmpq $0, taken@GOTPCREL(%rip)
	call taken
	call taken@PLT
	movq by_table@GOTPCREL(%rip), %rdi
	call called@PLT
	ret
	.data
	.quad taken + 8, alone, by_table, called + 8
	.long alone - ., by_table
	.weak taken, alone, by_table, called
