/* refused: whether such a name is defined, which it is: it was not */
PHDRS { all PT_LOAD FLAGS(7); }
SECTIONS {
  . = 0x10000;
  told = DEFINED(__stop_hooks) ? 1 : 2;
  .text : { *(.text) } :all
  hooks : { *(hooks) }
  .data : { *(.data) }
  /DISCARD/ : { *(.extra) *(.bss) *(.note.*) }
}
