/* error: the counter moved backwards inside a section */
PHDRS { all PT_LOAD FLAGS(7); }
SECTIONS {
  . = 0x10000;
  .text : { *(.text) } :all
  .data : { *(.data) . = 1; }
  /DISCARD/ : { *(.extra) *(.bss) *(.note.*) }
}
