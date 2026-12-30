/* refused: a section that is no note in a program header of notes: ld makes it one */
PHDRS { all PT_LOAD FLAGS(7); note PT_NOTE; }
SECTIONS {
  . = 0x10000;
  .text : { *(.text) } :all
  .data : { *(.data) } :all :note
  /DISCARD/ : { *(.extra) *(.bss) *(.note.*) }
}
