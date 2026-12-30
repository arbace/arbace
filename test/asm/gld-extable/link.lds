/* an exception table between code and data */
PHDRS { all PT_LOAD FLAGS(7); }
SECTIONS {
  . = 0x10000;
  .text : { *(.text) } :all
  __ex_table : { *(__ex_table) }
  .data : { *(.data) }
  /DISCARD/ : { *(.bss) *(.note.*) }
}
