/* What stays with a section when another is put behind it, and what moves on. Our own, for gld-check (EPL-1.0). */
SECTIONS
{
  . = 0x1000;
  .rodata : { *(.rodata) }
  behind_read = .;
  PROVIDE(asked = . + 1);
  ASSERT(behind_read == 0x1001, "the names' end stays")
  . = ALIGN(256);
  code = .;
  .text : { *(.text) }
  behind_code = .;
  .other : { *(.other) }
  behind_other = .;
  . = ALIGN(4096);
  .data : AT(ADDR(.data) - 0x400) { *(.data) }
  behind_data = .;
  . = ALIGN(128);
  .bss : { *(.bss) }
  behind_bss = .;
  . = ALIGN(4);
  .sign : { LONG(5) }
  ends = .;
}
