# a set with a name no type has, and an unused word
	.section	.BTF_ids, "a", @progbits
# a word's name: which word it is, what it is called, how many words it speaks for
	.macro	word	n, called, words=1
	__BTF_ID__\called = first + 4 * \n
	.size	__BTF_ID__\called, 4 * \words
	.type	__BTF_ID__\called, @object
	.endm
first:	.long	0, 0, 0, 0, 0
	word	0, set__s, 5
	word	1, func__late__21
	word	2, func__gone__22
	word	4, func__f1__23
