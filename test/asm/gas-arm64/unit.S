// gcc: -DROWS=3 -mlittle-endian -mabi=lp64 -fno-PIE -O2 -fmacro-prefix-map=un=over/un
/* A unit as a compiler's driver takes it: the names the compiler for this machine defines, a header beside it, its own name in the text. */
#include "unit.h"

	.text
	ENTER(measure)
	mov	w0, #__ARM_ARCH
	mov	w1, #ROWS		// a remark
#if defined(__AARCH64EL__) && !defined(__AARCH64EB__)
	ldr	w2, [x3, OFFSET(2)]
#else
	.error "the other order"
#endif
#ifdef __PIC__
	adrp	x4, :got:table
#else
	adr_to	x4, table
#endif
	LEAVE(measure)

	.section .rodata, "a"
table:	.rept	ROWS
	.hword	__SIZEOF_POINTER__, __SIZEOF_WCHAR_T__
	.endr
	.byte	__CHAR_UNSIGNED__, __ELF__
	.asciz	__FILE__
#if __ASSEMBLER__ && !defined(__STDC_VERSION__) && !defined __x86_64__
	.asciz	NAMED(rows)
#endif
