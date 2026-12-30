/* refused: a loaded segment without contents */
SECTIONS {
  . = 0x20000;
  .text : { *(.text) }
  .data : { *(.data) }
  . = 0x24000;
  .gone : { . += 8; }
  /DISCARD/ : { *(.extra) *(.bss) *(.note.*) }
}
