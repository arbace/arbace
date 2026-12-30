# in a module: names of the base, of both, of its own
	.section	.BTF_ids, "a", @progbits
# a word's name: which word it is, what it is called, how many words it speaks for
	.macro	word	n, called, words=1
	__BTF_ID__\called = first + 4 * \n
	.size	__BTF_ID__\called, 4 * \words
	.type	__BTF_ID__\called, @object
	.endm
first:	.long	0, 0, 0, 0, 0, 0, 0
	word	0, func__f1__33
	word	1, func__own__34
	word	2, struct__two__35
	word	3, func__f2__36
	word	4, set__s, 3
	word	5, func__own__37
	word	6, func__f1__38
