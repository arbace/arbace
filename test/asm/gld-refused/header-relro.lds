/* refused: PT_GNU_RELRO, which ld writes as none */
PHDRS { all PT_LOAD FLAGS(7); relro 0x6474e552; }
SECTIONS {
  . = 0x10000;
  .text : { *(.text) } :all
  .data : { *(.data) }
  /DISCARD/ : { *(.extra) *(.bss) *(.note.*) }
}
