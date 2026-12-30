# a kfunc of two sets, its flags not the same
	.section	.BTF_ids, "a", @progbits
# a word's name: which word it is, what it is called, how many words it speaks for
	.macro	word	n, called, words=1
	__BTF_ID__\called = first + 4 * \n
	.size	__BTF_ID__\called, 4 * \words
	.type	__BTF_ID__\called, @object
	.endm
first:	.long	0, 1, 0, 5, 0, 7, 0, 1, 0, 4
	word	0, set8__s, 6
	word	2, func__late__29
	word	4, func__f1__30
	word	6, set8__t, 4
	word	8, func__late__31
