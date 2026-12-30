# A library's member that is asked for weakly alone stays where it is; one that is asked for comes, and what it asks for. Our own, for gld-check (EPL-1.0).
	.globl _start
	.text
_start:	ret
	.weak maybe
	.data
	.quad maybe, wanted
