# The linker's non-allocated sections, review 613's F1 probe (test/asm/link-nonalloc/oracle.bash, the oracle tier's, by hand)
	.section	.text.f,"axG",%progbits,f,comdat
	.globl	f
f:
	.file	1 "b.c"
	.loc	1 7 0
	nop
.Lfb:
	ret
	.section	.debug_info,"",%progbits
	.quad	.Lfb
	.quad	f
	.section	.debug_ranges,"",%progbits
	.quad	.Lfb
	.section	.debug_loc,"",%progbits
	.quad	.Lfb
