/* error: the script reads a symbol nobody defines */
PHDRS { all PT_LOAD FLAGS(7); }
SECTIONS {
  . = 0x10000;
  .text : { *(.text) } :all
  .data : { *(.data) }
  x = nobody;
  /DISCARD/ : { *(.extra) *(.bss) *(.note.*) }
}
