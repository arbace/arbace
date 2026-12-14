# The linker's non-allocated sections, review 613's F1 probe (test/asm/link-nonalloc/oracle.bash, the oracle tier's, by hand)
	.text
	.globl	_start
_start:
.Lb0:
	.file	1 "a.c"
	.loc	1 1 0
	call	f
	.loc	1 2 0
	movl	$60, %eax
	syscall
.Le0:
	.section	.text.f,"axG",@progbits,f,comdat
	.globl	f
f:
	.loc	1 5 0
	ret
	.weak	w
	.section	.debug_info,"",@progbits
	.quad	.Lb0
	.quad	.Le0
	.quad	f
	.long	.Le0-.Lb0
	.quad	w
	.long	.Lb0
	.section	.debug_ranges,"",@progbits
	.quad	.Lb0
	.quad	f
	.quad	w
	.section	.debug_loc,"",@progbits
	.quad	w
	.section	.debug_names,"",@progbits
	.quad	w
	.section	.comment.x,"",@progbits
	.quad	.Lb0
	.quad	w+5
