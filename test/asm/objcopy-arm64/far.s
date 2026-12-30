// Words that wait for names nobody has: enough of them that the loader's numbers for them are, in the table of all names, those of names that go
	.data
	.balign	8
	.irp	n, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20
	.weak	far\n
	.quad	far\n
	.endr
