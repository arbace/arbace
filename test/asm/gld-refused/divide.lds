/* error: a division by zero */
PHDRS { all PT_LOAD FLAGS(7); }
SECTIONS {
  . = 0x10000;
  .text : { *(.text) } :all
  .data : { *(.data) }
  x = 1 / 0;
  /DISCARD/ : { *(.extra) *(.bss) *(.note.*) }
}
