/* ends: an address too far for the field that is to hold it */
PHDRS { all PT_LOAD FLAGS(7); }
SECTIONS {
  far = 0x123456789;
  . = 0x10000;
  .text : { *(.text) } :all
  .data : { *(.data) }
  /DISCARD/ : { *(.extra) *(.bss) *(.note.*) }
}
