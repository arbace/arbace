# a set of several kinds, one name in two of them
	.section	.BTF_ids, "a", @progbits
# a word's name: which word it is, what it is called, how many words it speaks for
	.macro	word	n, called, words=1
	__BTF_ID__\called = first + 4 * \n
	.size	__BTF_ID__\called, 4 * \words
	.type	__BTF_ID__\called, @object
	.endm
first:	.long	0, 0, 0, 0
	word	0, set__s, 4
	word	1, struct__ty__18
	word	2, func__f1__19
	word	3, typedef__ty__20
