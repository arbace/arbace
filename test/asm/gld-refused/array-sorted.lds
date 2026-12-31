/* Our own, for gld-check. */
ENTRY(_start)
PHDRS { all PT_LOAD FLAGS(7); }
SECTIONS { . = 0x10000; .text : { *(.text) } :all .list : { *(SORT_BY_INIT_PRIORITY(.init_array.*)) *(.data) } :all .bss : { *(.bss) } :all }
