/* refused: a gap in a program header that is neither loaded nor of notes: ld does not count it in the length in memory */
PHDRS { all PT_LOAD FLAGS(7); other 0x6474e553; }
SECTIONS {
  . = 0x10000;
  .text : { *(.text) } :all
  .one : { BYTE(1) } :all :other
  .two : ALIGN(64) { BYTE(2) }
  .data : { *(.data) } :all
  /DISCARD/ : { *(.extra) *(.bss) *(.note.*) }
}
