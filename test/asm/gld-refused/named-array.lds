/* refused: data in an output section whose type ld says by its name */
PHDRS { all PT_LOAD FLAGS(7); }
SECTIONS {
  . = 0x10000;
  .text : { *(.text) } :all
  .init_array : { *(.data) }
  /DISCARD/ : { *(.extra) *(.bss) *(.note.*) }
}
