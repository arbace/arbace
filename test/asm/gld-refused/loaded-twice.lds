/* refused: a section in a second loaded segment too */
PHDRS { all PT_LOAD FLAGS(7); again PT_LOAD FLAGS(6); }
SECTIONS {
  . = 0x10000;
  .text : { *(.text) } :all
  .data : { *(.data) } :all :again
  /DISCARD/ : { *(.extra) *(.bss) *(.note.*) }
}
