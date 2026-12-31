/* Our own, for gld-check. */
PHDRS { all PT_LOAD FLAGS(7); }
SECTIONS
{
  . = 0x200000;
  .text : { *(.text) } :all
  hooks : ALIGN(16) { *(hooks) }
  tail : { *(tail) }
  .dotted : { *(.dotted) }
  __start_taken = 0x77;
  taken : { *(taken) }
  own : { *(own) }
  nothing : { *(nothing) }
  .refs : { *(.refs) }
  /DISCARD/ : { *(.data) *(.bss) *(.note.*) }
}
