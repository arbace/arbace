/* refused: a position-independent output with the dynamic linker's sections */
SECTIONS {
  . = 0;
  .text : { *(.text) }
  .data : { *(.data) }
  /DISCARD/ : { *(.extra) *(.bss) *(.note.*) }
}
