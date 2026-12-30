/* links: a section in the order of another, left out */
PHDRS { all PT_LOAD FLAGS(7); }
SECTIONS {
  . = 0x10000;
  .text : { *(.text) } :all
  .data : { *(.data) }
  /DISCARD/ : { *(.extra) *(.tied) *(.bss) *(.note.*) }
}
