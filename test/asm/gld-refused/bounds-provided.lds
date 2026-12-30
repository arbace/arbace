/* refused: a name ld gives the end of a section, provided: the script's number stood */
PHDRS { all PT_LOAD FLAGS(7); }
SECTIONS {
  . = 0x10000;
  PROVIDE(__stop_hooks = 1);
  .text : { *(.text) } :all
  hooks : { *(hooks) }
  .data : { *(.data) }
  /DISCARD/ : { *(.extra) *(.bss) *(.note.*) }
}
