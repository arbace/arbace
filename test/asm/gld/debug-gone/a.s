# what debugging information says of a place in a section left out: by a local name, a global one, an address, a distance, in each kind of section
	.text
	.globl _start
_start:
stays:	nop
	.section .unwanted, "ax"
	nop
local:	nop
	.globl	seen
seen:	nop
	.macro	speaks name
	.section \name, "", @progbits
	.quad	local, local + 4, seen, seen + 8, stays
	.long	0x5a5a5a5a, local - .
	.quad	seen - .
	.endm
	speaks	.debug_info
	speaks	.debug_ranges
	speaks	.debug_rnglists
	speaks	.debug_loc
	speaks	.debug_frame
	speaks	.line
