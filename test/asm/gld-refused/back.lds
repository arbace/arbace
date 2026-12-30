/* refused: sections loaded in another order, and no PHDRS */
SECTIONS {
  . = 0x20000;
  .text : { *(.text) }
  . = 0x10000;
  .data : { *(.data) }
  /DISCARD/ : { *(.extra) *(.bss) *(.note.*) }
}
