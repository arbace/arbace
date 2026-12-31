/* refused: an address read from the counter behind a section with an address of its own and nothing in it: GNU ld reads it from there (0x20000), the counter's value elsewhere is another */
PHDRS { all PT_LOAD FLAGS(7); }
SECTIONS {
  . = 0x10000;
  .text : { *(.text) } :all
  .far 0x20000 : { *(.nobody) }
  .data ALIGN(16) : { *(.data) }
  /DISCARD/ : { *(.extra) *(.bss) *(.note.*) }
}
