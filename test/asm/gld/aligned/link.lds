/* Our own, for gld-check (EPL-1.0). */
PHDRS { all PT_LOAD FLAGS(7); }
SECTIONS
{
  before = DEFINED(late) ? 1 : 2;
  . = 0x200000;
  early = ALIGNOF(.one);
  .text : { *(.text) } :all
  .one : AT(0x300104) ALIGN(64) { *(.one) LONG(ALIGNOF(.one)) LONG(DEFINED(late) ? 7 : 8) }
  .two : { *(.two) }
  .three 0x200101 : ALIGN(32) { *(.three) }
  .four : { *(.four) }
  late = 3;
  after = DEFINED(late) ? 1 : 2;
  known = DEFINED(object_s) ? 1 : 2;
  absent = DEFINED(nobody_s) ? 1 : 2;
  a1 = ALIGNOF(.one); a2 = ALIGNOF(.two); a3 = ALIGNOF(.three);
  m1 = LOADADDR(.one); m2 = LOADADDR(.two); m3 = LOADADDR(.three); m4 = LOADADDR(.four);
  /DISCARD/ : { *(.data) *(.bss) *(.note.*) }
}
