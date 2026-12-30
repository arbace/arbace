/* links: the others' script without a fault */
PHDRS { all PT_LOAD FLAGS(7); }
SECTIONS {
  . = 0x10000;
  .text : { *(.text) } :all
  .data : { *(.data) }
  /DISCARD/ : { *(.extra) *(.bss) *(.note.*) }
}
hanging = ABSOLUTE(_start) ? 3 : typed;
