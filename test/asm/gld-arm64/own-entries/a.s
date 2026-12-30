// Which size of an entry has an output section that holds a table for the loader and more? With two entries in .relr.dyn and one in .rela.dyn.
	.data
	.balign	8
	.xword	here, here
	.byte	0
	.weak	absent
	.xword	absent
here:
	.section .one, "a"
	.byte	1
