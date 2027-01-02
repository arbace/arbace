/* of two objects that say their branches are tracked ld makes one note: refused; what one alone says it leaves out */
PHDRS { all PT_LOAD FLAGS(7); }
SECTIONS {
  . = 0x10000;
  .text : { *(.text) } :all
  .note : { *(.note.*) }
  .data : { *(.data) }
  /DISCARD/ : { *(.extra) *(.bss) }
}
