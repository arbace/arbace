/* refused: behind an address of a section with nothing in it, one before the last that is loaded elsewhere: its load address was another */
PHDRS { all PT_LOAD FLAGS(7); }
SECTIONS {
  . = 0x10000;
  .text : { *(.text) } :all
  .void : AT(0x30000) { *(.void) }
  .far 0x20000 : { *(.nobody) }
  .extra : { *(.extra) }
  .data : { *(.data) }
  /DISCARD/ : { *(.bss) *(.note.*) }
}
