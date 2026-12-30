/* a linker's script of our own, made by the preprocessor: names that hold operators, patterns, text beside expansions */
#include "l.h"
#define SECT(x) x : { *(x) *(x.*) KEEP(*(SORT_NONE(.##x))) }
#define STEP(n) . = ALIGN(n);
#define BOUND(s, sec) s##_start = .; sec s##_end = .;
OUTPUT_FORMAT("elf64-x86-64")	/* gone */
SECTIONS
{
	. = BASE + SIZEOF_HEADERS;

	.text : AT(ADDR(.text) - OFFSET) {
		STEP(PAGE) *(.text .text.[0-9a-zA-Z_]*)
		BOUND(__own, *(.own..text) *(.own$text-x))
	} :text =0xcccc
	SECT(.data)
	/DISCARD/ : { *(.note.*) *(EXCLUDE_FILE(*a.o) .x*) }
#ifdef __ASSEMBLY__
	x = DEFINED(y)?y:BASE;y-z = 0;
#endif
	ASSERT(. <= PAGE*2, "it's too \
large")
}
