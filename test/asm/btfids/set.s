# sets out of their order, two of them, one name in both, a name twice
	.section	.BTF_ids, "a", @progbits
# a word's name: which word it is, what it is called, how many words it speaks for
	.macro	word	n, called, words=1
	__BTF_ID__\called = first + 4 * \n
	.size	__BTF_ID__\called, 4 * \words
	.type	__BTF_ID__\called, @object
	.endm
first:	.long	0, 0, 0, 0, 0, 0, 0
	word	0, set__s, 4
	word	1, func__late__13
	word	2, func__f1__14
	word	3, func__late__15
	word	4, set__t, 3
	word	5, func__f2__16
	word	6, func__f1__17
