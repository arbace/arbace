/* The link of a.s: its text at the address sorttable.txt speaks of, then the tables, each with the bounds the kernel's sorttable looks up by name. Arbace's own, EPL-1.0. */
ENTRY(_start)
PHDRS { whole PT_LOAD; }
SECTIONS
{
	.text 0x10000 : { *(.text) } :whole
	.data : { *(.data) }
	.bss : { *(.bss) }

	__ex_table : {
		__start___ex_table = .;
		*(__ex_table)
		__stop___ex_table = .;
	}

	/* the rows' places before the rows: a word each, so they begin at a whole word */
	.orc_unwind_ip : ALIGN(8) {
		__start_orc_unwind_ip = .;
		*(.orc_unwind_ip)
		__stop_orc_unwind_ip = .;
	}
	.orc_header : { *(.orc_header) }
	.orc_unwind : ALIGN(8) {
		__start_orc_unwind = .;
		*(.orc_unwind)
		__stop_orc_unwind = .;
	}

	/* what the kernel fills when it starts; two words are more than so small a text needs */
	.orc_lookup : ALIGN(8) {
		orc_lookup = .;
		. = . + 8;
		orc_lookup_end = .;
	}

	/DISCARD/ : { *(.note*) *(.comment) }
}
