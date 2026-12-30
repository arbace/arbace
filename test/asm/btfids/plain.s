# a list: the four kinds, one name of two kinds, of several types, an unused word
	.section	.BTF_ids, "a", @progbits
# a word's name: which word it is, what it is called, how many words it speaks for
	.macro	word	n, called, words=1
	__BTF_ID__\called = first + 4 * \n
	.size	__BTF_ID__\called, 4 * \words
	.type	__BTF_ID__\called, @object
	.endm
first:	.long	0, 0, 0, 0, 0, 0, 0
	word	0, struct__two__1
	word	1, union__uni__2
	word	2, typedef__ty__3
	word	3, struct__ty__4
	word	4, func__f2__5
	word	6, func__f1__6
