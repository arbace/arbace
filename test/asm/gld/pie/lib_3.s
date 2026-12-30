# needed by a.s
	.text
	.globl from_lib, taken
	.hidden taken
from_lib:	call second
taken:	ret
	.data
	.byte 3
