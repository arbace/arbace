/* Our own, for gld-check (EPL-1.0). */
PHDRS { all PT_LOAD FLAGS(7); }
SECTIONS { . = 0x200000; .text : { *(.text) } :all .data : { *(.data) } /DISCARD/ : { *(.bss) *(.note.*) } }
