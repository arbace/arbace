/* refused: a section aligned to more than the largest page: its segment said a page */
PHDRS { all PT_LOAD FLAGS(7); }
SECTIONS {
  . = 0x10000;
  .text : { *(.text) } :all
  .data : ALIGN(0x10000) { *(.data) }
  /DISCARD/ : { *(.extra) *(.bss) *(.note.*) }
}
