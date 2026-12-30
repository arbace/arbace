# A shared object whose files have no frames, by a script that keeps them: one of the link's own stands, with nothing in it. Our own, for gld-check (EPL-1.0).
	.globl one, two
	.text
one:	nop
two:	ret
