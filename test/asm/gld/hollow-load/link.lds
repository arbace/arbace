/* Our own, for gld-check (EPL-1.0). */
SECTIONS
{
  . = 0x200000;
  .text : AT(ADDR(.text) - 0x100000) { *(.text) }
  .far : { *(.far) }
  .void : { *(.void) }
  .none : { *(.none) }
  .less : { *(.less) }
  .void2 : AT(ADDR(.void2) + 0x20000) ALIGN(64) { *(.nobody) }
  .more : { *(.more) }
  .told (INFO) : AT(0x500000) { *(.told) }
  l1 = LOADADDR(.far); l2 = LOADADDR(.void); l3 = LOADADDR(.none); l4 = LOADADDR(.less); l5 = LOADADDR(.void2); l6 = LOADADDR(.more); l7 = LOADADDR(.told);
  /DISCARD/ : { *(.data) *(.bss) *(.note.*) }
}
