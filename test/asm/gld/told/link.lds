/* Our own, for gld-check. */
PHDRS { all PT_LOAD FLAGS(7); }
SECTIONS { . = 0x200000; .text : { *(.text) } :all .data : { *(.data) } /DISCARD/ : { *(.bss) *(.note.*) } }
