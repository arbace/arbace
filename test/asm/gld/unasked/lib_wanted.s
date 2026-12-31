# A member that is fetched, and asks weakly itself. Our own, for gld-check.
	.globl wanted
	.weak perhaps
	.data
wanted:	.quad perhaps
