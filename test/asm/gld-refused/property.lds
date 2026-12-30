/* refused: one object of two says its branches are tracked: the image said it for both */
PHDRS { all PT_LOAD FLAGS(7); }
SECTIONS {
  . = 0x10000;
  .text : { *(.text) } :all
  .note : { *(.note.*) }
  .data : { *(.data) }
  /DISCARD/ : { *(.extra) *(.bss) }
}
