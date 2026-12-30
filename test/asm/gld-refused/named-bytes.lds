/* refused: bytes of the script alone in an output section whose flags ld says by its name */
PHDRS { all PT_LOAD FLAGS(7); }
SECTIONS {
  . = 0x10000;
  .text : { *(.text) } :all
  .tdata : { BYTE(1) }
  .data : { *(.data) }
  /DISCARD/ : { *(.extra) *(.bss) *(.note.*) }
}
