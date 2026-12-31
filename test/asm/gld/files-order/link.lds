/* Our own, for gld-check. */
PHDRS { all PT_LOAD FLAGS(7); }
SECTIONS { . = 0x200000; .first : { BYTE(1) } :all .bss : { *(.bss) } .gone_empty : { *(.gone_empty) } .words : { *c.o(.words) *(.words) *(.empty) } .last : { *(.last) }
/DISCARD/ : { *(.text) *(.data) *(.note.*) } }
