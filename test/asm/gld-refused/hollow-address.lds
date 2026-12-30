/* refused: a statement behind a section with an address of its own and nothing in it: the next one's address was another */
PHDRS { all PT_LOAD FLAGS(7); }
SECTIONS {
  . = 0x10000;
  .text : { *(.text) } :all
  .far 0x20000 : { *(.nobody) }
  behind = .;
  .data : { *(.data) }
  /DISCARD/ : { *(.extra) *(.bss) *(.note.*) }
}
