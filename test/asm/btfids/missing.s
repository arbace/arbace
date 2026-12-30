# names no type has, one only declared, one of another kind
	.section	.BTF_ids, "a", @progbits
# a word's name: which word it is, what it is called, how many words it speaks for
	.macro	word	n, called, words=1
	__BTF_ID__\called = first + 4 * \n
	.size	__BTF_ID__\called, 4 * \words
	.type	__BTF_ID__\called, @object
	.endm
first:	.long	0, 0, 0, 0
	word	0, func__f1__9
	word	1, func__gone__10
	word	2, struct__open__11
	word	3, union__ty__12
