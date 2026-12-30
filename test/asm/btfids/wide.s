# over a table whose numbers need more than 16 bits: ids, and flags of more than 8 bits (4,101 and 65,537) that go with their functions; a name no type has
	.section	.BTF_ids, "a", @progbits
# a word's name: which word it is, what it is called, how many words it speaks for
	.macro	word	n, called, words=1
	__BTF_ID__\called = first + 4 * \n
	.size	__BTF_ID__\called, 4 * \words
	.type	__BTF_ID__\called, @object
	.endm
first:	.long	0, 0, 0, 4101, 0, 65537, 0, 0, 0
	word	0, set8__s, 6
	word	2, func__late__39
	word	4, func__f1__40
	word	6, struct__two__41
	word	7, func__own__42
	word	8, union__uni__43
