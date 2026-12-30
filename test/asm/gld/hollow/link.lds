/* Our own, for gld-check (EPL-1.0). */
PHDRS { all PT_LOAD FLAGS(7); }
SECTIONS
{
  . = 0x200000;
  .text : { *(.text) } :all
  .nobody : ALIGN(256) { *(.nobody) ASSERT(. == 0, "at its start"); }
  .bare : ALIGN(16) { *(.bare) }
  .ro : { *(.ro) }
  .wide : { *(.wide) }
  .rw : { *(.rw) }
  .far 0x300000 : { *(.far) }
  .zeros : { *(.zeros) }
  .nobody2 : { *(.nobody) }
  .info (INFO) : { *(.info) }
  .late : { *(.late) }
  .nobody3 : { *(.nobody) }
  a1 = ADDR(.nobody); l1 = LOADADDR(.nobody); n1 = ALIGNOF(.nobody);
  a2 = ADDR(.bare); l2 = LOADADDR(.bare);
  a3 = ADDR(.wide); a4 = ADDR(.far); a5 = ADDR(.nobody2); l5 = LOADADDR(.nobody2); a6 = ADDR(.nobody3);
  z = SIZEOF(.nobody);
  /DISCARD/ : { *(.data) *(.bss) *(.note.*) }
}
