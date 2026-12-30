/* refused: ld would load the headers before the first section */
SECTIONS {
  . = 0x10200;
  .text : { *(.text) }
  .data : { *(.data) }
  /DISCARD/ : { *(.extra) *(.bss) *(.note.*) }
}
