# A member that is fetched, and asks weakly itself. Our own, for gld-check (EPL-1.0).
	.globl wanted
	.weak perhaps
	.data
wanted:	.quad perhaps
