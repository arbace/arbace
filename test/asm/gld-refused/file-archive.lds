/* refused: a member of an archive named as ARCHIVE:FILE */
PHDRS { all PT_LOAD FLAGS(7); }
SECTIONS {
  . = 0x10000;
  .text : { *lib.a:a.o(.text) *(.text) } :all
  .data : { *(.data) }
  /DISCARD/ : { *(.extra) *(.bss) *(.note.*) }
}
