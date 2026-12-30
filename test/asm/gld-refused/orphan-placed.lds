/* a section no statement names, behind the one of its kind */
PHDRS { all PT_LOAD FLAGS(7); }
SECTIONS {
  . = 0x10000;
  .text : { *(.text) } :all
  .rodata : { *(.rodata) }
  .data : { *(.data) }
}
