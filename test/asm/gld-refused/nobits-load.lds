/* refused: a section without contents before one with some, loaded elsewhere than its segment: its place in the file was another */
PHDRS { all PT_LOAD FLAGS(7); }
SECTIONS {
  . = 0x10000;
  .text : { *(.text) } :all
  .room : AT(ADDR(.room) + 0x100) { . += 4; }
  .data : { *(.data) }
  /DISCARD/ : { *(.extra) *(.bss) *(.note.*) }
}
