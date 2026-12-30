# a kind that is none of the four
	.section	.BTF_ids, "a", @progbits
# a word's name: which word it is, what it is called, how many words it speaks for
	.macro	word	n, called, words=1
	__BTF_ID__\called = first + 4 * \n
	.size	__BTF_ID__\called, 4 * \words
	.type	__BTF_ID__\called, @object
	.endm
first:	.long	0
	word	0, enum__en__32
