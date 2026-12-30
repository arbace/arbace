# sets with flags: the flags go with their functions
	.section	.BTF_ids, "a", @progbits
# a word's name: which word it is, what it is called, how many words it speaks for
	.macro	word	n, called, words=1
	__BTF_ID__\called = first + 4 * \n
	.size	__BTF_ID__\called, 4 * \words
	.type	__BTF_ID__\called, @object
	.endm
first:	.long	0, 2, 0, 5, 0, 9, 0, 7, 0, 0, 0, 1, 0, 0
	word	0, set8__s, 8
	word	2, func__late__24
	word	4, func__f2__25
	word	6, func__f1__26
	word	8, set8__t, 6
	word	10, func__n__27
	word	12, func__f0__28
