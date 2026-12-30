# the same function in two sets that are not of kfuncs (their own flags even), its flags not the same
	.section	.BTF_ids, "a", @progbits
# a word's name: which word it is, what it is called, how many words it speaks for
	.macro	word	n, called, words=1
	__BTF_ID__\called = first + 4 * \n
	.size	__BTF_ID__\called, 4 * \words
	.type	__BTF_ID__\called, @object
	.endm
first:	.long	0, 0, 0, 5, 0, 7, 0, 0, 0, 4
	word	0, set8__s, 6
	word	2, func__late__36
	word	4, func__f1__37
	word	6, set8__t, 4
	word	8, func__late__38
