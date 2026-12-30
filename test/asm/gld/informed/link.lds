/* Our own, for gld-check (EPL-1.0). */
PHDRS { all PT_LOAD; }
SECTIONS
{
  . = 0x200000;
  .text : { *(.text) } :all
  .told (INFO) : { *(.told) }
  .behind : { *(.behind) }
  .told2 (INFO) : { *(.told2) }
  .behind2 : { *(.behind2) }
  .given : { *(.nobody) LONG(1) }
  .given2 : { LONG(1) *(.nobody) }
  .given3 : { *(.nobody) here = .; LONG(1) }
  /DISCARD/ : { *(.data) *(.bss) *(.note.*) }
}
