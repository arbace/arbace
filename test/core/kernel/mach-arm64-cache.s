# arm64 on the flat dialect (doc/core/SPEC.md §47.5): a cache line cleaned and invalidated (dc civac), which no row means: of the system
# instructions only dc zva has one, so refused by the record and its operands.
# exit: 0
	.text
	.globl	_start
_start:
	adrp	x0, word
	add	x0, x0, :lo12:word
	dc	civac, x0
	mov	x0, #0
	mov	x8, #93
	svc	#0
	.data
word:	.xword	0
