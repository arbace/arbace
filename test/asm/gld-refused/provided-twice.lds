/* refused: two PROVIDEs of a name that is asked for: the last one stood */
PHDRS { all PT_LOAD FLAGS(7); }
SECTIONS {
  PROVIDE(nobody = 1);
  PROVIDE(nobody = 2);
  . = 0x10000;
  .text : { *(.text) } :all
  .data : { *(.data) }
  /DISCARD/ : { *(.extra) *(.bss) *(.note.*) }
}
