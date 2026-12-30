/* refused: a script without PHDRS */
SECTIONS {
  . = 0x10000;
  .text : { *(.text) }
  .data : { *(.data) }
  /DISCARD/ : { *(.extra) *(.bss) *(.note.*) }
}
