/* refused: x=1 inside SECTIONS is a name to ld */
PHDRS { all PT_LOAD FLAGS(7); }
SECTIONS {
  . = 0x10000;
  .text : { *(.text) } :all
  .data : { *(.data) }
  x=1;
  /DISCARD/ : { *(.extra) *(.bss) *(.note.*) }
}
